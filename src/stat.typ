// 확률과 통계에서 쓰는 기호, 표, 그림. src/draw.typ과 함께 원고 위쪽에서 불러온다
//   #import "/src/draw.typ": *
//   #import "/src/stat.typ": *
//   기호: $nP(5, 2)$ 순열  $nC(5, 2)$ 조합  $nH(3, 7)$ 중복조합  $nPi(3, 4)$ 중복순열  $PP(A)$ 확률  $PP(cnd(B, A))$ 조건부확률
//         $EE(X)$ 평균  $VV(X)$ 분산  $NN(m, sigma^2)$ 정규분포  $BB(n, p)$ 이항분포  $xb$ 표본평균  $ph$ 표본비율
//   표: #tabl_dist([$X$], [0], [1], [합계], [$PP(X=x)$], ..) 가로로 읽는 분포표   #tabl_z(("1.0", "0.3413"), ..) 표준정규분포표
//   그림: venn2, venn3 벤다이어그램  sut 수형도  slots 빈칸  road 도로망  nc 정규곡선  bars 막대
#import "draw.typ": *
#import "hwpeq.typ": upright
#let _op(s, n, r) = math.attach(upright(s), bl: n, br: r)
#let nP(n, r) = _op("P", n, r)
#let nC(n, r) = _op("C", n, r)
#let nH(n, r) = _op("H", n, r)
#let nPi(n, r) = math.attach(math.op("Π"), bl: n, br: r)
#let PP(x) = $"P"(#x)$.body
#let EE(x) = $"E"(#x)$.body
#let VV(x) = $"V"(#x)$.body
#let NN(a, b) = $"N"(#a, space #b)$.body
#let BB(a, b) = $"B"(#a, space #b)$.body
#let cnd(a, b) = $#a mid(|) #b$.body
#let xb = $overline(X)$.body
#let ph = $hat(p)$.body
#let qh = $hat(q)$.body
#let O = $"○"$.body   // 표에서 해당함

// 분포표의 바탕: 위아래는 검은 선, rules번째 행 앞에는 회색 선(auto면 모든 행 사이)
#let make_table(cols, rows, rules: auto, inset: 1.5mm, ..cells) = {
  let edge(y) = table.hline(y: y, stroke: thk_box + clr_text)
  table(columns: cols, align: center + horizon, inset: inset, stroke: none, edge(0),
    ..(if rules == auto { range(1, rows) } else { rules }).map(y => table.hline(y: y, stroke: thk_row + clr_line)), edge(rows), ..cells)
}
// 첫 칸이 이름인 가로 분포표. ncol은 한 줄의 칸 수(없으면 "합계" 칸까지를 한 줄로 본다)
#let tabl_dist(ncol: auto, ..cells) = {
  let cs = cells.pos()
  let n = if ncol == auto { let k = cs.position(x => x in ([합계], [계])); if k == none { cs.len() / 2 } else { k + 1 } } else { ncol }
  let rows = calc.ceil(cs.len() / n)
  make_block(make_table((auto,) + (1fr,) * (n - 1), rows, table.vline(x: 1, stroke: thk_row + clr_line), ..cs))
}
#let tabl_z(..rows) = box({ set text(..fmt_line(8pt, lead: 4mm)); make_table((11mm, 22mm), rows.pos().len() + 1, rules: (1,), inset: (x: 1mm, y: .8mm), $z$, $PP(0 <= Z <= z)$, ..rows.pos().flatten().map(x => [#x])) })

#let nc(m, s) = x => calc.exp(-(x - m) * (x - m) / (2 * s * s)) / (s * calc.sqrt(2 * calc.pi))
// 정규곡선 한 장. fills: ((시작, 끝), ..), marks: ((값, 글), ..)   단위는 표준편차, 가운데가 0
#let bell(w: 52, h: 24, fills: (), marks: (), lbs: (), axis: none) = { let f = nc(0, 1)
  cv(w, h, (-3.4, 3.4), (-.09, .43), ..fills.enumerate().map(((i, p)) => ar(f, p.at(0), p.at(1), c: if calc.odd(i) { C.fill } else { FF })),
    arw((-3.3, 0), (3.35, 0), c: C.t90, w: .2mm), fn(f, -3.2, 3.2, c: ACC), ..marks.map(p => gl((p.at(0), 0), (p.at(0), f(p.at(0))))), ..marks.map(p => lb((p.at(0), 0), p.at(1), d: "b")),
    ..lbs.map(p => lb((p.at(0), p.at(1)), p.at(2), d: "c")), ..if axis != none { (lb((3.35, 0), axis, d: "tl", g: .7),) } else { () }) }

// 이름표가 든 원, 네모
#let nd(p, body, r: 2.1, c: C.t90, fill: white) = E => { let (x, y) = (E.T)(p); place(top + left, dx: x - r * 1mm, dy: y - r * 1mm, circle(radius: r * 1mm, fill: fill, stroke: .5pt + c, inset: 0pt, align(center + horizon, body))) }
#let ndl(p, body, c: C.t90, fill: white) = nd(p, body, c: c, fill: fill)
#let rect_(a, b, c: C.t90, w: .5pt, fill: none) = poly(a, (b.at(0), a.at(1)), b, (a.at(0), b.at(1)), c: c, w: w, fill: fill, close: true)

// 빈칸: #slots([첫째], [둘째], ..) 아래에 설명을 달려면 각 칸을 (글, 설명)으로
#let slots(w: 13mm, ..a) = box(grid(columns: a.pos().map(_ => w), column-gutter: 2mm, row-gutter: 1.2mm, align: center + horizon,
  ..a.pos().map(x => box(width: w, height: 7mm, stroke: .5pt + C.t65, align(center + horizon, if type(x) == array { x.at(0) } else { x }))),
  ..if a.pos().any(x => type(x) == array) { a.pos().map(x => text_small(if type(x) == array { x.at(1) } else { [] })) } else { () }))

// 벤다이어그램
#let venn2(w: 44, la: $A$, lb_: $B$, fa: none, fab: none, fb: none, ta: none, tab: none, tb: none, u: true) = {
  let s = calc.sqrt(1 - .36)
  geo(w / 4.4, (-2.2, 2.2), (-1.35, 1.35), ..if u { (rect_((-2.15, -1.3), (2.15, 1.3)),) } else { () },
    ..if fa != none { (circ((-.6, 0), 1, c: none, w: 0pt, fill: fa),) } else { () }, ..if fb != none { (circ((.6, 0), 1, c: none, w: 0pt, fill: fb),) } else { () },
    ..if fab != none { (E => (poly(..range(31).map(i => { let t = (-53.13 + 106.26 * i / 30) * dg; (-.6 + calc.cos(t), calc.sin(t)) }), ..range(31).map(i => { let t = (126.87 + 106.26 * i / 30) * dg; (.6 + calc.cos(t), calc.sin(t)) }), c: none, w: 0pt, fill: fab))(E),) } else { () },
    circ((-.6, 0), 1, w: .6pt), circ((.6, 0), 1, w: .6pt), lb((-1.75, .95), la, d: "c"), lb((1.75, .95), lb_, d: "c"),
    ..if ta != none { (lb((-.98, 0), ta, d: "c"),) } else { () }, ..if tab != none { (lb((0, 0), tab, d: "c"),) } else { () }, ..if tb != none { (lb((.98, 0), tb, d: "c"),) } else { () })
}

// 도로망: 가로 m칸, 세로 n칸의 격자. cut: 뺄 선분 ((x1, y1, x2, y2), ..), num: 점마다 적을 수 ((x, y, 글), ..)
#let road(m, n, s: 8, cut: (), num: (), more: ()) = geo(s, (-.6, m + .6), (-.6, n + .6),
  ..range(m).map(i => range(n + 1).map(j => (i, j, i + 1, j))).flatten().chunks(4).filter(q => q not in cut).map(q => ln((q.at(0), q.at(1)), (q.at(2), q.at(3)), w: .6pt)),
  ..range(m + 1).map(i => range(n).map(j => (i, j, i, j + 1))).flatten().chunks(4).filter(q => q not in cut).map(q => ln((q.at(0), q.at(1)), (q.at(2), q.at(3)), w: .6pt)),
  ..more, ..num.map(q => lb((q.at(0), q.at(1)), q.at(2), d: "tl", g: .5, c: ACC)))

// 막대: ((이름, 높이), ..)
#let bars(w, h, top_, data, wd: .7, c: FF, names: true) = cv(w, h, (-.2, data.len() + .2), (-top_ * .16, top_),
  ..data.enumerate().map(((i, d)) => rect_((i + .5 - wd / 2, 0), (i + .5 + wd / 2, d.at(1)), c: C.t50, fill: c)),
  ln((-.1, 0), (data.len() + .1, 0), w: .2mm), ..if names { data.enumerate().map(((i, d)) => lb((i + .5, 0), d.at(0), d: "b")) } else { () })

// 수형도: 가지는 배열 (이름, (가지, ..)) 또는 이름
#let sut(..kids, gap: 5, step: 13) = {
  let kid(k) = if type(k) == array { k } else { (k, ()) }
  let leaves(k) = { let (_, ks) = kid(k); if ks.len() == 0 { 1 } else { ks.map(leaves).sum() } }
  let depth(k) = { let (_, ks) = kid(k); if ks.len() == 0 { 1 } else { 1 + calc.max(..ks.map(depth)) } }
  let ks = kids.pos(); let H = ks.map(leaves).sum(); let D = calc.max(..ks.map(depth))
  let go(k, x, y0, from) = { let (t, sub) = kid(k); let n = leaves(k); let y = y0 + n / 2; let out = ()
    if from != none { out.push(ln((from.at(0) + .26, from.at(1)), (x - .26, y), c: C.t50, w: .5pt)) }
    out.push(lb((x, y), t, d: "c")); let yy = y0; for s in sub { out += go(s, x + 1, yy, (x, y)); yy += leaves(s) }; out }
  let cmds = (); let y = 0; for k in ks { cmds += go(k, 0, y, none); y += leaves(k) }
  cv(D * step, H * gap, (-.5, D - .5), (H, 0), ..cmds.map(f => E => f(E)))
}
