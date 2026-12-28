// diag_: 관계, 흐름, 트리, 그래프
#import "tokens.typ": *
#import "text.typ": *
#import "draw.typ"

#let diag_rel(sign: "→", ..cells) = {
  let fills = cells.pos().map(x => get_fill(x).at(0))
  let a = cells.pos().map(x => get_fill(x).at(1))
  make_block(slot: "wide", context {
    chk_rule(a.len() < 2 or a.len() > 4, "관계 박스는 2~4개입니다")
    let prose = a.enumerate().map(((i, x)) => box(height: 9mm, inset: (x: len_in), stroke: none, fill: if fills.at(i) { clr_fill }, { place(top + left, dx: -len_in, draw_frame(measure(x).width + len_in * 2, 9mm, clr_line)); align(horizon, x) }))
    let whole = grid(columns: a.len() * 2 - 1, align: horizon, ..prose.intersperse(box(width: len_unit, align(center, text(fill: clr_sub, sign)))))
    let is_over = measure(whole).width > len_body + 0.1mm
    chk_rule(is_over, "관계 박스가 본문 폭 120mm를 넘습니다. 글을 줄이거나 #diag_flow를 쓰세요")
    // 넘치면 다음 줄로 이어 놓는다
    if is_over { set par(leading: len_in); prose.enumerate().map(((i, x)) => box({ if i > 0 { box(width: len_unit, height: 9mm, align(center + horizon, text(fill: clr_sub, sign))) }; x })).join(sym.zws) } else { whole }
  })
}
#let diag_flow(sign: "→", body) = {
  let a = get_parts(body).filter(x => x.func() == terms.item)
  if a.len() < 2 or a.len() > 5 { panic("흐름은 ‘/ 단계: 설명’ 2~5줄입니다. 더 길면 단계(/)나 표를 쓰세요") }
  let wid = (60mm, 40mm, 30mm, 25mm).at(a.len() - 2)
  make_block(context {
    let s = st_conf.get()
    // 글은 본문 시작선에, 세로줄은 글에서 2mm 왼쪽에. 본문이 판면 끝에서 시작하면 한 눈금 들인다
    let indent = if s.body_x < len_unit { len_unit } else { 0mm }
    let cells = a.enumerate().map(((i, x)) => {
      let name = text_key(x.term)
      let is_last = i == a.len() - 1
      let w = if is_last { len_body - indent - wid * i } else { wid }
      grid.cell(stroke: none, box(width: w, {
        block(above: 0pt, below: len_in, width: 100%, { name
        if i < a.len() - 1 {
          let x0 = measure(name).width + 1.5mm; let x1 = w - len_barflow - 1.5mm
          if sign == "→" {
            place(top + left, dx: x0, dy: 3mm, line(length: x1 - x0 - 1mm, stroke: thk_box + clr_sub))
            place(top + left, dx: x1 - 1.7mm, dy: 2.15mm, polygon(fill: clr_sub, (0mm, 0mm), (1.7mm, 0.85mm), (0mm, 1.7mm)))
          } else { place(top + left, dx: x0, box(width: x1 - x0, align(center, text(fill: clr_sub, sign)))) }
        } })
        block(above: len_in, width: 100%, inset: (right: if is_last { 0mm } else { len_barflow + len_in }), x.description)
      }))
    })
    let g = grid(columns: a.len(), ..cells)
    let h = measure(g).height
    pad(left: indent, { for i in range(a.len()) { place(top + left, dx: wid * i - len_barflow, box(width: thk_bar, height: h, fill: clr_line)) }
    g })
  })
}

// ── 트리 ──
#let get_branch(b) = {
  let parts = get_parts(b)
  let name = parts.filter(x => x.func() not in (list.item, parbreak) and x != [ ] or (x == [ ])).join()
  (name: name, kids: parts.filter(x => x.func() == list.item).map(x => get_branch(x.body)))
}
#let get_root(body) = {
  let a = get_parts(body).filter(x => x.func() == list.item)
  if a.len() != 1 { panic("트리의 시작은 하나여야 합니다") }
  get_branch(a.at(0).body)
}
#let get_depth(n) = 1 + calc.max(0, ..n.kids.map(get_depth))
#let get_leaves(n) = if n.kids.len() == 0 { 1 } else { n.kids.map(get_leaves).sum() }
// 분수 지수로 줄이 6mm보다 커진 만큼. 가지는 늘 글줄에 맞춘다
#let get_over(h) = calc.rem(calc.round(h / 1mm), 6) * 1mm
#let clr_tree(s) = color.mix((s.accent, 60%), (white, 40%), space: rgb)
#let diag_tree(body) = {
  let t = get_root(body)
  if get_depth(t) > 3 { panic("갈라지는 트리는 3층까지입니다. 넘으면 #diag_nest를 쓰세요") }
  make_block(context {
    let s = st_conf.get()
    let txt(n, d) = if d == 0 { text(weight: 700, n.name) } else { n.name }
    let wids = (0mm, 0mm, 0mm)
    let meas(n, d, wids) = { let w = measure(txt(n, d)).width; wids.at(d) = calc.max(wids.at(d), w.to-absolute()); for k in n.kids { wids = meas(k, d + 1, wids) }; wids }
    wids = meas(t, 0, wids).map(w => calc.ceil(w / len_unit - 0.001) * len_unit)
    let starts = (0mm, wids.at(0) + 15mm, wids.at(0) + wids.at(1) + 30mm)
    let hgt(n, d) = if n.kids.len() == 0 { 9mm } else { calc.max(9mm, n.kids.map(k => hgt(k, d + 1)).sum() + if d == 0 { len_in * (n.kids.len() - 1) } else { 0mm }) }
    let draw(n, d, y) = {
      let c = y + hgt(n, d) / 2
      place(top + left, dx: starts.at(d), dy: c - len_line / 2 - get_over(measure(txt(n, d)).height), txt(n, d))
      let segs = ()
      let ky = y
      let x0 = starts.at(d) + measure(txt(n, d)).width + 1.5mm
      for (i, k) in n.kids.enumerate() {
        let kh = hgt(k, d + 1); let kc = ky + kh / 2
        let bend = calc.max(x0, starts.at(d) + wids.at(d) + 1.5mm); let x1 = starts.at(d + 1) - 1.5mm; let m = (bend + x1) / 2
        segs.push(curve(stroke: thk_bar + clr_tree(s), curve.move((x0, c)), curve.line((bend, c)), curve.cubic((m, c), (m, kc), (x1, kc))))
        draw(k, d + 1, ky)
        ky += kh + if d == 0 { len_in } else { 0mm }
      }
      for x in segs { place(top + left, x) }
    }
    block(height: hgt(t, 0) + 3mm, width: 100%, draw(t, 0, 1.5mm))
  })
}
#let diag_nest(body) = {
  let t = get_root(body)
  if get_depth(t) > 4 { panic("정렬 트리는 4층까지입니다") }
  make_block(context {
    let s = st_conf.get()
    let step = len_unit * 2
    let txt(n, d) = block(width: len_body - step * d, if d == 0 { text(weight: 700, n.name) } else { n.name })
    let own_h(n, d) = measure(txt(n, d)).height
    let hgt(n, d) = own_h(n, d) + n.kids.map(k => hgt(k, d + 1)).sum(default: 0mm)
    let draw(n, d, y) = {
      place(top + left, dx: step * d, dy: y, txt(n, d))
      let x = step * d + 1.2mm; let y0 = y + own_h(n, d) - 0.6mm; let r = 1.8mm; let x1 = step * (d + 1) - 0.8mm
      let ky = y + own_h(n, d); let segs = ()
      for (i, k) in n.kids.enumerate() {
        let c = ky + get_over(own_h(k, d + 1)) + len_line / 2; let is_outer = i == 0 or i == n.kids.len() - 1; let is_last = i == n.kids.len() - 1
        let seg = place(top + left, curve(stroke: thk_bar + clr_tree(s), curve.move((x, if is_outer { y0 } else { c - r })), curve.line((x, c - r)), curve.quad((x, c), (x + r, c)), curve.line((x1, c))))
        segs.push(seg)
        draw(k, d + 1, ky)
        ky += hgt(k, d + 1)
      }
      segs.join()
    }
    block(height: hgt(t, 0), width: 100%, draw(t, 0, 0mm))
  })
}
// ── 그래프 ──
// 식을 주면 규격(55 × 51mm)대로 그린다. 축, 곡선, 점은 src/draw.typ의 것을 쓴다
//   scale 1눈금의 mm   origin 왼쪽 위에서 원점까지의 mm   hlines ((높이, 글), ..)   drops ((x값, 글), ..)   points (x값, ..)
#let diag_plot(fn, x: (-1.6, 1.6), scale: (10.2, 2.9), origin: (21, 24), label: none, caption: none, hlines: (), drops: (), points: ()) = {
  let (sx, sy) = scale; let (cx, cy) = origin; let (wid, hgt) = (55, 46)
  let (x0, x1) = (-cx / sx, (wid - cx) / sx); let (y0, y1) = ((cy - hgt) / sy, cy / sy)
  let at(a) = (a, fn(a))
  block(width: wid * 1mm, height: 51mm, above: 0pt, below: 0pt, {
    draw.cv(wid, hgt, (x0, x1), (y0, y1),
      ..hlines.map(((b, txt)) => draw.ln((x0, b), (x1, b), c: clr_aux, w: thk_box)),
      ..hlines.map(((b, txt)) => draw.lb((x1, b), txt, d: "tl", g: 0.4)),
      draw.axes(),
      ..drops.map(((a, txt)) => draw.gl(at(a), (a, 0))),
      ..drops.map(((a, txt)) => draw.lb((a, 0), txt, d: if fn(a) >= 0 { "b" } else { "t" })),
      draw.fn(fn, ..x),
      ..((0,) + drops.map(p => p.at(0)) + points).map(a => draw.dot(at(a))),
      ..if label != none { (draw.lb((3.5 / sx, y1 - 3.2 / sy), label, g: 0),) })
    if caption != none { place(top + left, dy: 47mm, text(..fmt_line(8pt, lead: 4mm), fill: clr_sub, caption)) }
  })
}
