// tabl_: 표
#import "tokens.typ": *
#import "text.typ": *

// 회색 바탕: 칸을 #comp_fill[…]로 감싸거나, 줄과 열의 차례(1부터)를 준다. 예: fill_row: 1, fill_col: (2, 3)
#let tabl_cmpr(ncol, fill_row: (), fill_col: (), ..cells) = {
  // ncol은 열의 수(2 이상)나 열 폭의 목록: 4 또는 (20mm, 1fr, 1fr)
  let col_w = if type(ncol) == array { ncol } else { ("2": (len_col * 2, 1fr), "3": (len_col, len_col * 2, 1fr), "4": (len_col, 25mm, 25mm, 1fr), "5": (len_col,) * 5).at(str(ncol), default: (len_col,) + (1fr,) * (ncol - 1)) }
  let ncol = col_w.len()
  let a = cells.pos()
  let (fr, fc) = ((fill_row,).flatten(), (fill_col,).flatten())
  if calc.rem(a.len(), ncol) != 0 { panic("표의 칸 수가 열 수로 나누어지지 않습니다") }
  make_block(split: a.len() / ncol > 8, {
    chk_rule(ncol < 3 or ncol > 5, "표의 열은 첫 열을 합쳐 3~5개입니다")
    for (i, r) in a.chunks(ncol).enumerate() {
      if i > 0 { draw_sep }
      let c = r.map(get_fill)
      let fills = c.enumerate().map(((j, x)) => x.at(0) or i + 1 in fr or j + 1 in fc)
      let r = c.map(x => x.at(1))
      if fills.any(x => x) { make_cells(col_w, fills, r.map(x => if i == 0 { text(weight: 600, x) } else { x }), pad_y: 1.5mm); continue }
      block(above: 0pt, below: 0pt, inset: (y: 1.5mm), grid(columns: col_w, column-gutter: len_unit, align: horizon,
        ..r.map(x => if i == 0 { text(weight: 600, x) } else { x })))
    }
  })
}
#let tabl_clue(fill_row: (), ..cells) = {
  let a = cells.pos()
  let fr = (fill_row,).flatten()
  if calc.rem(a.len(), 3) != 0 { panic("단서는 [보이는 것][떠올릴 것][예] 세 칸씩입니다") }
  make_block(slot: "wide", context {
    let s = st_conf.get()
    pad(left: -s.body_x, {
      draw_sep
      for (i, r) in a.chunks(3).enumerate() {
        let c = r.map(get_fill)
        let fills = c.map(x => x.at(0) or i + 1 in fr)
        let r = c.map(x => x.at(1))
        if fills.any(x => x) { make_cells((40mm, 45mm, 1fr), fills, (text(weight: 700, r.at(0)), r.at(1), r.at(2)), min_h: 12mm); draw_sep; continue }
        make_row(12mm, (40mm, len_unit, 45mm, len_unit, 1fr), text(weight: 700, r.at(0)), [], r.at(1), [], r.at(2)); draw_sep }
    })
  })
}
