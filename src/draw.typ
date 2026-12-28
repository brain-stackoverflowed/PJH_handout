// 좌표로 그리는 그림. #diag_plot도 이것으로 그린다. 도형이나 여러 그래프를 그릴 때는 원고 위쪽에서 따로 불러온다
//   #import "/src/draw.typ": *
//   cv(너비, 높이, x범위, y범위, 그릴 것, ..)   geo(1단위의 mm, x범위, y범위, 그릴 것, ..): 가로세로 비율이 같은 도형
//   그릴 것: axes 축, fn 함수, ln 선분, poly 꺾은선, circ 원, arc 호, gl 점선, dot 점, lb 글, rt 직각 표시, arw 화살표, arca 호 화살표
//   줄임말: P K FF 색, cs 원 위의 점, ex lg 지수·로그함수, ar 넓이 칠하기, dd 적분의 d, pm mp 부호의 변화
//   놓기: #diag_figs((그림, [설명]), ..)   #diag_side(그림)[왼쪽 글]
#import "tokens.typ": *
#import "config.typ": cfg_accent
#import "text.typ": *
#import "hwpeq.typ": upright
#let C = (main: cfg_accent, t90: clr_text, t65: clr_sub, t50: clr_aux, fill: rgb("#EDEDEE"))
#let ACC = C.main

// 그림을 한 줄에 둘씩 놓는다. 하나면 본문 폭을 다 쓰고, 셋이면 한 줄에 셋을 놓는다
#let diag_figs(..a) = make_block({
  let cell(f) = stack(spacing: len_in / 2, f.at(0), if f.len() > 1 { text_small(f.at(1)) })
  let a = a.pos()
  let (cols, gap) = if a.len() == 1 { (1, 0mm) } else if a.len() == 3 { ((1fr,) * 3, len_unit) } else { ((55mm, 55mm), len_unit * 2) }
  grid(columns: cols, column-gutter: gap, row-gutter: len_in, align: bottom, ..a.map(cell))
})
// 왼쪽에 글, 오른쪽에 그림
#let diag_side(fig, caption: none, body) = make_block(grid(columns: (1fr, auto), column-gutter: len_unit, align: (left + horizon, center + horizon), body,
  { fig; if caption != none { block(above: len_in / 2, text_small(caption)) } }))

#let cv(w, h, xr, yr, ..cmds) = { let T(p) = ((p.at(0) - xr.at(0)) / (xr.at(1) - xr.at(0)) * w * 1mm, (yr.at(1) - p.at(1)) / (yr.at(1) - yr.at(0)) * h * 1mm)
  let E = (T: T, xr: xr, yr: yr); box(width: w * 1mm, height: h * 1mm, { set text(..fmt_line(8pt, lead: 4mm)); set align(left); for c in cmds.pos() { place(top + left, c(E)) } }) }
// 축 비율이 같은 캔버스(도형용): s = 1단위의 mm
#let geo(s, xr, yr, ..cmds) = cv((xr.at(1) - xr.at(0)) * s, (yr.at(1) - yr.at(0)) * s, xr, yr, ..cmds)
#let _st(c, w, d) = (paint: c, thickness: w, dash: if d { (1.1mm, .8mm) } else { none }, cap: "butt", join: "round")
#let poly(..ps, c: C.t90, w: thk_plot, dash: false, fill: none, close: false) = E => { let q = ps.pos().map(E.T)
  curve(stroke: if w == 0pt { none } else { _st(c, w, dash) }, fill: fill, curve.move(q.at(0)), ..q.slice(1).map(x => curve.line(x)), ..if close { (curve.close(),) } else { () }) }
#let ln(a, b, c: C.t90, w: thk_plot, dash: false) = poly(a, b, c: c, w: w, dash: dash)
#let gl(a, b) = poly(a, b, c: C.t50, w: .5pt, dash: true)
#let fn(f, a, b, n: 90, c: C.t90, w: thk_plot, dash: false) = E => { let segs = ((),); let (lo, hi) = E.yr
  for i in range(n + 1) { let x = a + (b - a) * i / n; let y = f(x); if y >= lo and y <= hi { segs.last().push((E.T)((x, y))) } else if segs.last().len() > 0 { segs.push(()) } }
  for s in segs { if s.len() > 1 { place(top + left, curve(stroke: _st(c, w, dash), curve.move(s.at(0)), ..s.slice(1).map(x => curve.line(x)))) } } }
#let pcv(f, a, b, n: 60, c: C.t90, w: thk_plot, dash: false, fill: none) = E => (poly(..range(n + 1).map(i => f(a + (b - a) * i / n)), c: c, w: w, dash: dash, fill: fill))(E)
#let circ(o, r, c: C.t90, w: thk_plot, dash: false, fill: none) = pcv(t => (o.at(0) + r * calc.cos(t), o.at(1) + r * calc.sin(t)), 0, 2 * calc.pi, n: 90, c: c, w: w, dash: dash, fill: fill)
#let arc(o, r, a, b, c: C.t90, w: .6pt, dash: false) = pcv(t => (o.at(0) + r * calc.cos(t), o.at(1) + r * calc.sin(t)), a * calc.pi / 180, b * calc.pi / 180, n: 36, c: c, w: w, dash: dash)
#let _head(p, d, c, z: 1.7mm) = { let (x, y) = p; let L = calc.sqrt(d.at(0) * d.at(0) + d.at(1) * d.at(1)); let (u, v) = (d.at(0) / L, d.at(1) / L)
  place(top + left, polygon(fill: c, (x, y), (x - z * u + z * .36 * v, y - z * v - z * .36 * u), (x - z * u - z * .36 * v, y - z * v + z * .36 * u))) }
#let arw(a, b, c: C.t50, w: .6pt) = E => { place(top + left, poly(a, b, c: c, w: w)(E)); let (p, q) = ((E.T)(a), (E.T)(b)); _head(q, ((q.at(0) - p.at(0)) / 1mm, (q.at(1) - p.at(1)) / 1mm), c) }
#let arca(o, r, a, b, c: ACC, w: .8pt) = E => { place(top + left, arc(o, r, a, b, c: c, w: w)(E)); let f(t) = (E.T)((o.at(0) + r * calc.cos(t * calc.pi / 180), o.at(1) + r * calc.sin(t * calc.pi / 180))); let (p, q) = (f(b - (b - a) * .06), f(b)); _head(q, ((q.at(0) - p.at(0)) / 1mm, (q.at(1) - p.at(1)) / 1mm), c) }
#let dot(p, open: false, c: C.t90) = E => { let (x, y) = (E.T)(p); place(top + left, dx: x - .75mm, dy: y - .75mm, circle(radius: .75mm, fill: if open { white } else { c }, stroke: if open { .7pt + c } else { none })) }
// lb(점, 글, 방향): 방향은 "r" "l" "t" "b" "tr" "tl" "br" "bl" "c"
#let lb(p, body, d: "r", g: 1.1, c: C.t90, bg: false) = E => { let (x, y) = (E.T)(p); context { let b = text(fill: c, body); if bg { b = box(fill: white, inset: .5mm, b) }; let m = measure(b); let dx = -m.width / 2; let dy = -m.height / 2
  if "r" in d { dx = g * 1mm } else if "l" in d { dx = -m.width - g * 1mm }; if d.starts-with("t") { dy = -m.height - g * 1mm } else if d.starts-with("b") { dy = g * 1mm }
  place(top + left, dx: x + dx, dy: y + dy, b) } }
#let axes(o: true, x: $x$, y: $y$) = E => { let (x0, x1) = E.xr; let (y0, y1) = E.yr
  place(top + left, arw((x0, 0), (x1, 0), c: C.t90, w: 0.2mm)(E)); place(top + left, arw((0, y0), (0, y1), c: C.t90, w: 0.2mm)(E))
  place(top + left, lb((x1, 0), x, d: "bl", g: .9)(E)); place(top + left, lb((0, y1), y, d: "bl", g: .9)(E)); if o { place(top + left, lb((0, 0), text(size: 7.5pt)[O], d: "bl", g: .8)(E)) } }
// 직각 표시: 꼭짓점 p, 두 방향의 각(도)
#let rt(p, a, b, s: .22) = { let f(t) = (s * calc.cos(t * calc.pi / 180), s * calc.sin(t * calc.pi / 180)); let (u, v) = (f(a), f(b)); let (x, y) = p
  poly((x + u.at(0), y + u.at(1)), (x + u.at(0) + v.at(0), y + u.at(1) + v.at(1)), (x + v.at(0), y + v.at(1)), c: C.t50, w: .5pt) }
#let seg(s) = math.overline(math.upright(s))
#let pt(s) = math.upright(s)
#let dg = calc.pi / 180

// ── 원고가 함께 쓰는 줄임말 ──
#let P = C.main              // 포인트 색
#let K = C.t90               // 글자 색
#let FF = ACC.lighten(82%)   // 칠한 넓이
#let cs(r, d, o: (0, 0)) = (o.at(0) + r * calc.cos(d * dg), o.at(1) + r * calc.sin(d * dg))   // 중심 o, 반지름 r, 각 d(도)의 점
#let ex(a) = x => calc.pow(a, x)                 // 지수함수
#let lg(a) = x => calc.ln(x) / calc.ln(a)        // 로그함수
// 두 그래프 f와 g 사이의 넓이 칠하기. g를 빼면 x축까지
#let ar(f, a, b, g: x => 0, c: FF) = { let xs = range(61).map(i => a + (b - a) * i / 60); poly(..xs.map(x => (x, f(x))), ..xs.rev().map(x => (x, g(x))), c: none, w: 0pt, fill: c) }
#let dd = $upright(d)$       // 적분의 d
// 부호의 변화: + → −, − → +
#let pm = $class("normal", +) med class("normal", ->) med class("normal", -)$
#let mp = $class("normal", -) med class("normal", ->) med class("normal", +)$
