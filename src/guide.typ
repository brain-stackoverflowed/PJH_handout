// 가이드 문서용: 실제 컴포넌트 위에 치수선과 표시를 얹는 카드
#import "tokens.typ": *
#import "text.typ": *
#import "fonts.typ": font_body

#let gd_bg = rgb("#F1F2F2")
#let _t(size, body, ..a) = text(size: size, region: "XX", top-edge: 0.8em, bottom-edge: -0.2em, ..a, body)
#let _seg(x1, y1, x2, y2, w: thk_row, clr: clr_text) = place(top + left, line(start: (x1, y1), end: (x2, y2), stroke: w + clr))

// 입력 글. 바탕 없이 왼쪽 선만 둔다
#let gd_plain(it) = { set text(font: ("DejaVu Sans Mono", font_body), size: 7.5pt, weight: 400, region: "XX", top-edge: 0.8em, bottom-edge: -0.2em); set par(leading: 0.55em); it.lines.map(l => l.body).join(linebreak()) }
#let gd_code(it) = { show raw.where(block: true): gd_plain; it }

// 실제 크기로 짠 컴포넌트. 본문 시작선이 50mm에 온다
#let gd_live(body) = box(width: 170mm, pad(left: 50mm, block(width: 120mm, body)))
#let gd_hgt(body) = measure(gd_live(body)).height

// 견본 판. dims: ("v", x, y1, y2, 글) 세로 치수, ("h", y, x1, x2, 글) 가로 치수, ("m", 글자, x, y) 표시. 단위는 견본의 mm
#let gd_panel(body, dims: (), f: 0.8, ..more) = context {
  let h = gd_hgt(body)
  let dims = if type(dims) == function { dims(h) } else { dims }
  let below = if dims.any(d => d.at(0) == "h") { 11.5mm } else { 6.5mm }
  let ox = 11mm; let oy = 6.5mm
  let X(x) = ox + x * 1mm * f; let Y(y) = oy + (if type(y) == length { y } else { y * 1mm }) * f
  block(width: 100%, height: h * f + oy + below, fill: gd_bg, above: 0pt, below: 0pt, {
    place(top + left, dx: ox, dy: oy - 2.5mm, rect(width: 170mm * f, height: h * f + 5mm, fill: white))
    place(top + left, dx: ox, dy: oy, scale(f * 100%, origin: top + left, block(width: 170mm, height: h, gd_live(body))))
    for d in dims {
      if d.at(0) == "v" {
        let (_, x, a, b, t) = d; let (xx, a, b) = (X(x), Y(a), Y(b))
        _seg(xx - 1mm, a, xx + 1mm, a, w: 0.25mm); _seg(xx - 1mm, b, xx + 1mm, b, w: 0.25mm); _seg(xx, a, xx, b, w: 0.25mm)
        place(top + left, dx: xx + 1.8mm, dy: (a + b) / 2 - 1.1mm, _t(6.5pt, t, weight: 600))
      } else if d.at(0) == "h" {
        let (_, y, a, b, t) = d; let yy = if y == auto { Y(h) + 5.7mm } else { Y(y) }; let (a, b) = (X(a), X(b))
        if y == auto { _seg(a, Y(h) + 3.1mm, a, yy, clr: clr_line); _seg(b, Y(h) + 3.1mm, b, yy, clr: clr_line) }
        _seg(a, yy - 0.8mm, a, yy + 0.8mm, w: 0.25mm); _seg(b, yy - 0.8mm, b, yy + 0.8mm, w: 0.25mm); _seg(a, yy, b, yy, w: 0.25mm)
        let mid = (a + b) / 2
        place(top + left, dx: mid - 15mm, dy: yy + 1.3mm, box(width: 30mm, align(center, _t(6.5pt, t, weight: 600))))
      } else {
        // 표시가 서로 닿으면 다섯째 값으로 동그라미만 옮기고 선을 꺾는다
        let (c, x, y) = d.slice(1, 4); let cy = d.at(4, default: y)
        if cy == y { _seg(5.5mm, Y(y), X(x), Y(y), clr: clr_sub) } else {
          _seg(5.5mm, Y(cy), 9.5mm, Y(cy), clr: clr_sub); _seg(9.5mm, Y(cy), 9.5mm, Y(y), clr: clr_sub); _seg(9.5mm, Y(y), X(x), Y(y), clr: clr_sub)
        }
        place(top + left, dx: X(x) - 0.45mm, dy: Y(y) - 0.45mm, circle(radius: 0.45mm, fill: clr_logo))
        place(top + left, dx: 3mm, dy: Y(cy) - 1.9mm, box(width: 3.8mm, height: 3.8mm, radius: 50%, fill: clr_logo, align(center + horizon, _t(6.5pt, c, fill: white, weight: 700))))
      }
    }
  })
}
// 규격 표. 이름과 값이 두 쌍씩
#let gd_spec(..a) = {
  let r = a.pos()
  block(above: 0pt, below: 0pt, width: 100%, {
    set text(size: 8pt, region: "XX", top-edge: 0.95em, bottom-edge: -0.35em); set par(leading: 0.1em)
    for (i, q) in r.chunks(4).enumerate() {
      draw_sep
      block(above: 0pt, below: 0pt, inset: (y: 1.1mm), grid(columns: (20mm, 62mm, 20mm, 1fr), column-gutter: 2mm, ..q.enumerate().map(((j, x)) => if calc.even(j) { text(weight: 700, x) } else { x })))
    }
    draw_sep
  })
}
#let gd_card(name, title, use, code, panel, spec) = make_block(slot: "wide", context {
  let s = st_conf.get()
  pad(left: -s.body_x, stack(spacing: 2.5mm,
    { show heading: it => text(size: 12pt, weight: 700, fill: s.ink, it.body)
      box(width: 100%, { heading(level: 2, name); h(2.5mm); text(weight: 700, title); h(1fr); text_small(use) }) },
    panel,
    block(above: 0pt, below: 0pt, grid(columns: (20mm, 1fr), column-gutter: 2mm, _t(8pt, weight: 700, fill: s.ink)[입력], gd_code(code))),
    spec,
  ))
})

// 한눈에 보기 한 칸
#let gd_mini(name, title, body, tall: 23mm, wide: true, zoom: 0.62) = context {
  let s = st_conf.get()
  // wide: 제목 자리부터 쓰는 것. 아니면 본문 자리만 크게 보인다
  let (w, f) = if wide { (170mm, 0.46) } else { (120mm, zoom) }
  let live = if wide { gd_live(body) } else { box(width: 120mm, body) }
  let ht = measure(live).height * f
  block(width: 82mm, above: 0pt, below: 0pt, {
    block(above: 0pt, below: 1.5mm, { _t(9pt, name, weight: 700, fill: s.ink); h(2mm); _t(8pt, title, fill: clr_sub) })
    block(width: 82mm, height: tall, fill: gd_bg, clip: true, above: 0pt, below: 0pt, place(top + left, dx: if wide { 1.9mm } else { 4mm }, dy: calc.max(2mm, (tall - ht) / 2), scale(f * 100%, origin: top + left, block(width: w, height: ht / f, live))))
  })
}
#let gd_gallery(..a) = make_block(slot: "wide", context pad(left: -st_conf.get().body_x, grid(columns: (82mm, 82mm), column-gutter: 6mm, row-gutter: 5mm, ..a.pos())))

// 글로 된 카드. 그림 대신 표가 들어간다
#let gd_title(name, title, use) = make_block(slot: "wide", context {
  let s = st_conf.get()
  pad(left: -s.body_x, { show heading: it => text(size: 12pt, weight: 700, fill: s.ink, it.body)
    box(width: 100%, { heading(level: 2, name); h(2.5mm); text(weight: 700, title); h(1fr); text_small(use) }) })
})
#let gd_rows(cols, tall: 1.3mm, ..a) = make_block(slot: "wide", context pad(left: -st_conf.get().body_x, {
  set text(size: 8pt, region: "XX", top-edge: 0.95em, bottom-edge: -0.35em); set par(leading: 0.1em)
  show raw.where(block: true): gd_plain
  for r in a.pos().chunks(cols.len()) {
    draw_sep
    block(above: 0pt, below: 0pt, inset: (y: tall), breakable: false, grid(columns: cols, column-gutter: 3mm, align: horizon, ..r))
  }
  draw_sep
}))
// 쪽 그림 위의 치수. (글자, x, y) 또는 ("v"/"h", ...) 단위는 종이의 mm
#let gd_page(img, f: 0.33, ..notes) = {
  let ox = 30mm; let oy = 6mm; let P(v) = v * 1mm * f
  block(width: 100%, height: 297mm * f + 14mm, fill: gd_bg, above: 0pt, below: 0pt, {
    place(top + left, dx: ox, dy: oy, image(img, width: 210mm * f))
    for d in notes.pos() {
      if d.at(0) == "h" {
        let (_, y, a, b, t) = d; let yy = oy + P(y); let (a, b) = (ox + P(a), ox + P(b))
        _seg(a, yy - 0.8mm, a, yy + 0.8mm, w: 0.25mm); _seg(b, yy - 0.8mm, b, yy + 0.8mm, w: 0.25mm); _seg(a, yy, b, yy, w: 0.25mm)
        place(top + left, dx: (a + b) / 2 - 15mm, dy: yy + 1.2mm, box(width: 30mm, align(center, _t(6.5pt, t, weight: 600))))
      } else if d.at(0) == "v" {
        let (_, x, a, b, t) = d; let xx = ox + P(x); let (a, b) = (oy + P(a), oy + P(b))
        _seg(xx - 0.8mm, a, xx + 0.8mm, a, w: 0.25mm); _seg(xx - 0.8mm, b, xx + 0.8mm, b, w: 0.25mm); _seg(xx, a, xx, b, w: 0.25mm)
        place(top + left, dx: xx + 1.5mm, dy: (a + b) / 2 - 1.1mm, _t(6.5pt, t, weight: 600))
      } else {
        let (_, c, x, y, t) = d
        _seg(ox + P(x), oy + P(y), ox + 210mm * f + 12mm, oy + P(y), clr: clr_sub)
        place(top + left, dx: ox + 210mm * f + 12mm, dy: oy + P(y) - 1.9mm, box(width: 3.8mm, height: 3.8mm, radius: 50%, fill: clr_logo, align(center + horizon, _t(6.5pt, c, fill: white, weight: 700))))
        place(top + left, dx: ox + 210mm * f + 17.5mm, dy: oy + P(y) - 1.2mm, _t(7pt, t, weight: 600))
      }
    }
  })
}
