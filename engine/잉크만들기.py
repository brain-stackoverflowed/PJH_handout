# 잉크.h를 만든다: 글자마다 획이 실제로 차지하는 가로 범위(1000 = 1em). 글꼴을 바꾸면 다시 돌린다
#   pip install fonttools && python3 engine/잉크만들기.py
import pathlib
from fontTools.ttLib import TTFont
from fontTools.pens.basePen import BasePen
from fontTools.pens.boundsPen import BoundsPen
from fontTools.pens.transformPen import TransformPen
here = pathlib.Path(__file__).resolve().parent
SLANT = 0.344                                   # 조정.h의 A_기울기. 대문자는 엔진이 기울여 그린다
ink = {}
for name in ("PJHSuneungMath_Mid.otf", "PJHOpenEQ-Regular.otf"):   # 뒤의 글꼴이 먼저 쓰인다
    font = TTFont(here.parent / "fonts" / name)
    glyphs = font.getGlyphSet(); em = font["head"].unitsPerEm / 1000
    for code, glyph in font.getBestCmap().items():
        if not (0x21 <= code < 0x500 or 0x2000 <= code < 0x2c00 or 0xe000 <= code < 0xe200): continue
        pen = BoundsPen(glyphs); slant = SLANT if 0xe000 <= code <= 0xe019 else 0
        glyphs[glyph].draw(TransformPen(pen, (1, 0, slant, 1, 0, 0)))
        if pen.bounds: ink[code] = (round(pen.bounds[0] / em), round(pen.bounds[2] / em))
rows = "".join(f"{{{c},{a},{b}}},\n" for c, (a, b) in sorted(ink.items()))
(here / "잉크.h").write_text("// 자동 생성: 잉크만들기.py\ntypedef struct{unsigned short u;short x0,x1;}Ink;static const Ink INK[]={\n" + rows + "};\n#define NINK (int)(sizeof INK/sizeof INK[0])\n", encoding="utf-8")
print(len(ink))

# 작은글자.h: 지수와 첨자에 쓰는 작은 크기용 글자(ssty). 획이 굵고 폭이 넓어 작아도 읽힌다. 대문자는 본문 폭도 여기서 가져온다
font = TTFont(here.parent / "fonts" / "PJHSuneungMath_Mid.otf"); glyphs = font.getGlyphSet(); cmap = font.getBestCmap(); gsub = font["GSUB"].table
small = {}
for i in {i for r in gsub.FeatureList.FeatureRecord if r.FeatureTag == "ssty" for i in r.Feature.LookupListIndex}:
    for sub in gsub.LookupList.Lookup[i].SubTable: small.update(getattr(sub, "ExtSubTable", sub).alternates)
info = font["MATH"].table.MathGlyphInfo.MathItalicsCorrectionInfo          # 기운 글자가 폭 밖으로 나온 만큼 더할 값
lean = {g: v.Value for g, v in zip(info.Coverage.glyphs, info.ItalicsCorrection)}
def box(name):
    pen = BoundsPen(glyphs); glyphs[name].draw(pen); return glyphs[name].width + lean.get(name, 0), pen.bounds[0], pen.bounds[2]
code = {0xe000 + i: 0x1d434 + i for i in range(26)} | {0xe0e5 + i: 0x1d44e + i for i in range(26)} | {0xe0ec: 0x210e}
code |= {0xe034 + i: 0x31 + i for i in range(9)} | {0xe03d: 0x30, 0xe048: 0x2b, 0xe046: 0x2212}
code |= {c: c for c in [*range(0x41, 0x5b), *range(0x61, 0x7b)]}
code |= {57477 + i: 0x1d6e2 + i + (i >= 17) for i in range(24)} | {57501 + i: 0x1d6fc + i + (i >= 17) for i in range(24)}
lines = []
for c, u in sorted(code.items()):
    alt = small.get(cmap.get(u))
    if not alt or len(alt) < 2: print("없음", hex(c)); continue
    lines.append("{%d,%d,{%s},{%s},{%s}},\n" % (c, u, *(",".join(str(round(v)) for v in col) for col in zip(box(cmap[u]), box(alt[0]), box(alt[1])))))
(here / "작은글자.h").write_text("// 자동 생성: 잉크만들기.py\ntypedef struct{unsigned short g;int u;short w[3],x0[3],x1[3];}Opt;static const Opt OPT[]={\n" + "".join(lines) + "};\n#define NOPT (int)(sizeof OPT/sizeof OPT[0])\n", encoding="utf-8")
print(len(lines))

# 윤곽.h: 글자의 높이마다 획의 왼쪽 끝과 오른쪽 끝. 첨자와 이웃 글자를 획의 모양을 따라 띄우는 데 쓴다
LOW, STEP, BANDS = -300, 100, 14                # 높이 -300부터 100씩 14칸. 획이 없는 칸은 왼쪽 32000, 오른쪽 -32000
class Outline(BasePen):
    def __init__(self, glyphs, slant): super().__init__(glyphs); self.slant = slant; self.L = [32000] * BANDS; self.R = [-32000] * BANDS
    def dot(self, x, y):
        i = min(max(int((y - LOW) // STEP), 0), BANDS - 1); x += self.slant * y
        self.L[i] = min(self.L[i], round(x)); self.R[i] = max(self.R[i], round(x))
    def _moveTo(self, p): self.first = p
    def _lineTo(self, p):
        a = self._getCurrentPoint(); n = max(1, int(abs(p[1] - a[1]) // 20))
        for k in range(n + 1): self.dot(a[0] + (p[0] - a[0]) * k / n, a[1] + (p[1] - a[1]) * k / n)
    def _curveToOne(self, b, c, d):
        a = self._getCurrentPoint()
        for k in range(25):
            t = k / 24; s = 1 - t; self.dot(*(s**3 * a[i] + 3 * s * s * t * b[i] + 3 * s * t * t * c[i] + t**3 * d[i] for i in (0, 1)))
    def _closePath(self):
        if self._getCurrentPoint() != self.first: self._lineTo(self.first)
shape = {}
for name in ("PJHSuneungMath_Mid.otf", "PJHOpenEQ-Regular.otf"):
    font = TTFont(here.parent / "fonts" / name); glyphs = font.getGlyphSet(); cmap = font.getBestCmap()
    swap = code if name.startswith("PJHSuneung") else {}
    for c in ink:
        if (name.startswith("PJHOpen") and c in code) or cmap.get(swap.get(c, c)) is None: continue
        pen = Outline(glyphs, SLANT if 0xe000 <= c <= 0xe019 and c not in code else 0); glyphs[cmap[swap.get(c, c)]].draw(pen)
        shape[c] = pen.L, pen.R
rows = "".join("{%d,{%s},{%s}},\n" % (c, ",".join(map(str, a)), ",".join(map(str, b))) for c, (a, b) in sorted(shape.items()))
(here / "윤곽.h").write_text("// 자동 생성: 잉크만들기.py\ntypedef struct{unsigned short u;short L[%d],R[%d];}Shape;static const Shape SHAPE[]={\n" % (BANDS, BANDS) + rows + "};\n#define NSHAPE (int)(sizeof SHAPE/sizeof SHAPE[0])\n", encoding="utf-8")
print(len(shape))
