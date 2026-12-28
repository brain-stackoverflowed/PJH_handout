# 잉크.h를 만든다: 글자마다 획이 실제로 차지하는 가로 범위(1000 = 1em). 글꼴을 바꾸면 다시 돌린다
#   pip install fonttools && python3 engine/잉크만들기.py
import pathlib
from fontTools.ttLib import TTFont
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
