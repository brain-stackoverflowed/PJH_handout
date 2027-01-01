// comp_: 박스와 문제. 머리 이름은 문서마다 pjh_*.typ에서 정한다
#import "tokens.typ": *
#import "fonts.typ": *
#import "text.typ": *
#import "layout.typ": *

// 박스 머리. 이름이 길면 5mm씩 넓어지고 40mm까지 된다
#let make_label(kind, head) = context {
  let s = st_conf.get()
  let bg = (solid: s.accent, gray: clr_sub, dark: clr_text, line: white).at(kind)
  let clr = if kind == "line" { s.ink } else { white }
  let txt = text(..fmt_line(8pt), weight: 700, fill: clr, head)
  let wid = calc.max(len_col, calc.ceil((measure(txt).width + 3mm) / len_unit) * len_unit)
  if wid > len_col * 2 { panic("박스 머리 이름이 너무 깁니다. 한글 14자쯤까지 됩니다") }
  box(width: wid, height: len_line, fill: bg, {
    // 윗변은 박스의 윗선이 맡는다
    if kind == "line" { draw_frame(wid, len_line, s.accent, top: false) }
    align(center + horizon, txt)
  })
}
// 머리와 본문을 놓는 자리. 선이 있는 박스와 선 없는 말이 함께 쓴다
//   row   좁은 판형에서 머리 오른쪽에 놓을 것(이름, 조건)
#let make_side(label, row: (), body) = context {
  let s = st_conf.get()
  if s.stacked { stack(spacing: len_in, if row.len() == 0 { label } else { grid(columns: row.len() + 1, column-gutter: len_unit, label, ..row) }, pad(left: s.body_x, body)) }
  else { grid(columns: (s.body_x - len_unit * 2, len_body), column-gutter: len_unit, label, body) }
}
#let get_left(s) = if s.stacked { s.body_x } else { s.body_x - len_unit }
// 모든 박스의 바탕
//   head   머리 이름. 아무 글이나 된다
//   kind   "solid" 포인트 면, "gray" 회색 면, "line" 테두리
//   num    true면 같은 머리 이름끼리 1, 2, 3을 붙인다
//   sep    false면 단계 사이의 회색 선을 저절로 긋지 않는다. 선은 #comp_line으로 넣는다
//   fill   true면 박스 전체를 회색 바탕으로 한다. 일부만 칠할 때는 본문에서 #comp_fill[…]
//   cond_head  조건 앞에 붙는 말
//   note   이름 아래에 다는 작은 노트. 왼쪽 칸에는 이름과 노트만 온다. 조건은 본문의 첫 줄에 놓인다
//   칸     [본문] / [이름][본문] / [이름][조건][본문]
#let comp_box(head, kind: "solid", num: false, sep: true, cond_head: auto, fill: false, pad_y: auto, note: none, ..args) = {
  if type(head) != str { panic("comp_box의 첫 칸은 머리 이름입니다: #comp_box(\"정리\")[이름][본문]") }
  if kind not in ("solid", "gray", "line") { panic("kind는 solid, gray, line 가운데 하나입니다") }
  let a = args.pos()
  if a.len() == 0 { panic("박스에 본문이 없습니다") }
  let cnt = counter("box-" + head)
  let tag = if num { context [#head #cnt.display()] } else { head }
  if a.len() > 3 { panic("박스는 [이름][조건][본문] 세 칸까지입니다") }
  let body = a.last()
  let name = if a.len() > 1 { a.at(0) }
  let cond = if a.len() > 2 { a.at(1) }
  let cond_row = if cond != none { block(above: 0pt, below: 0pt, width: 100%, text_small(fmt_lead(text(weight: 600, if cond_head == auto { get_word("cond") } else { cond_head }), fmt_oneline(cond)))) }
  // 조건은 머리와, 그 아래의 첫 항목은 이름과 글줄을 맞춘다. 좁은 판형에서는 이름이 위에 있으므로 그대로 둔다
  //   0보다 작으면 항목을, 크면 이름을 그만큼 내린다
  let get_shift() = if cond == none or name == none or st_conf.get().stacked { 0mm } else { let d = get_lead(body); if d in (none, 0mm) { 0mm } else { d - len_in } }
  let rows = make_rows(body, sep: sep, pad_y: pad_y)
  let inner = { set par(spacing: len_in); cond_row; context { let d = get_shift(); if d < 0mm { block(above: 0pt, below: 0pt, height: -d) } }; rows }
  // 반 쪽보다 길면 쪽을 넘어 이어진다
  let split = () => measure(block(width: len_body, inner)).height > st_conf.get().page_h / 2
  make_block(slot: "wide", split: split, { if num { cnt.step() }; context {
    let s = st_conf.get()
    let clr = if kind == "gray" { clr_sub } else { s.accent }
    pad(left: -get_left(s), block(width: 100%, above: 0pt, below: 0pt, fill: if fill { clr_fill }, outset: (left: if fill { len_fill } else { 0pt }), {
      draw_rule(thk_box, clr)
      make_side(
        stack(make_label(kind, tag), ..if not s.stacked { (if name != none { v(len_in + calc.max(0mm, get_shift())); block(width: 100%, text(weight: 700, name)) }, if note != none { v(1.5mm); block(width: 100%, text_small(note)) }, if name != none { v(1.5mm) }) }),
        row: (text(weight: 700, fmt_oneline(name)), if note != none { text_small(fmt_oneline(note)) }), inner)
      draw_rule(thk_box, clr, at: bottom)
    }))
  } })
}
// 선 없는 말. 머리 이름과 본문만 있다
#let comp_note(head, body) = make_block(slot: "wide", context {
  let s = st_conf.get()
  pad(left: -get_left(s), make_side(make_label("dark", head), body))
})
// 문제 박스와 그 아래의 해설
#let comp_solv(head, sol_head: auto, uses_head: auto, uses: none, note: none, src, prob, expl) = {
  metadata((pjh: "wide"))
  let is_steps = get_parts(expl).any(x => x.func() == terms.item)
  context {
    let is_tall = measure(block(width: len_body, { prob; make_rows(edge: false, expl) })).height > st_conf.get().page_h / 2
    block(above: par.spacing, below: par.spacing, breakable: is_tall, width: 100%, {
    set par(spacing: len_in)
    comp_box(head, kind: "line", num: true, pad_y: len_in, note: note, src, prob)
    block(above: len_in, width: 100%, context {
      let s = st_conf.get()
      let name = text_key(if sol_head == auto { get_word("sol") } else { sol_head })
      let inner = { make_rows(edge: false, expl); if uses != none { block(above: len_in, text_small(fmt_lead(text(weight: 600, if uses_head == auto { get_word("uses") } else { uses_head }), uses))) } }
      let indent = if s.stacked and s.body_x < len_unit { len_unit } else { 0mm }
      let hgt = measure(block(width: len_body - indent, inner)).height
      let sol = if is_tall { block(width: 100%, stroke: (left: thk_bar + s.accent), outset: (left: len_barsol), inner) } else { place(top + left, dx: -len_barsol, rect(width: thk_bar, height: hgt, fill: s.accent)); inner }
      if s.stacked { stack(spacing: len_in, pad(left: -s.body_x, name), pad(left: indent, sol)) }
      else { place(top + left, dx: -get_left(s), dy: if is_steps { len_in } else { 0mm }, name); sol }
    })
  }) }
}
// 번호가 이어지는 문제
#let comp_prob(start: 1, body) = make_block(split: true, {
  let a = get_parts(body).filter(x => x.func() == enum.item)
  for (i, x) in a.enumerate() {
    block(above: if i == 0 { 0pt } else { len_gap }, below: 0pt, breakable: false, make_item(len_unit * 2, text_num(text(fill: clr_sub)[(#(start + i))]), x.body))
  }
})
