// 글: 줄 높이, 작은 글, 밑줄, 줄바꿈
#import "tokens.typ": *
#import "fonts.typ": font_src

// 글줄: 크기와 행간을 주면 줄 상자가 정확히 행간 높이가 된다
#let fmt_line(size, lead: len_line) = {
  let rest = (lead - size * 1.193) / 2
  (size: size, top-edge: rest + size * 0.952, bottom-edge: -(rest + size * 0.241))
}
// 옮겨 온 원문. 바탕체
#let text_orig(body) = text(font: font_src, body)
#let text_small(body) = text(..fmt_line(8pt), fill: clr_sub, body)
// 찾아가는 번호: 쪽 머리와 꼬리, 문제 번호, 정답 번호
#let text_num(b) = text(region: "XX", b)
// 소주제 이름 뒤에 붙는 딱지: #text_mark("실전")
#let text_mark(name) = metadata((mark: name))
#let is_mark(x) = x.func() == metadata and type(x.value) == dictionary and "mark" in x.value
// 폭을 채우는 가로선. 칸의 바깥에 붙는다: at은 top 또는 bottom
#let draw_rule(wght, clr, at: top) = place(at + left, dy: if at == bottom { wght / 2 } else { -wght / 2 }, line(length: 100%, stroke: wght + clr))
// 행과 단계 사이의 회색 가로선. 모든 표와 단계가 이 선을 쓴다
#let rule_row = draw_rule(thk_row, clr_line)
#let draw_sep = block(width: 100%, height: 0pt, above: 0pt, below: 0pt, rule_row)
// 테두리. 선을 상자 안쪽에 그려 바깥 크기가 그대로다. 이미 그어진 선 아래에 붙일 때는 top: false로 윗변을 뺀다
#let draw_frame(wid, hgt, clr, top: true) = {
  let up = if top { thk_box / 2 } else { 0mm }
  let side = thk_box + clr
  place(std.top + left, dx: thk_box / 2, dy: up, rect(width: wid - thk_box, height: hgt - thk_box / 2 - up, stroke: (left: side, right: side, bottom: side, top: if top { side })))
}
// 포인트 색의 굵은 말: 해설, 답, 흐름의 단계
#let text_key(body) = context text(weight: 700, fill: st_conf.get().ink, body)
// 앞에 붙는 말과 내용: 조건, 활용 개념, 그림 이름, 답
#let fmt_lead(head, body) = { head; h(1.5mm); body }
// 글은 조각으로 나누고, 표나 grid는 한 덩어리로 둔다
#let seq = [a *b*].func()
#let styled = [#set text(size: 1pt); a].func()
#let get_parts(it) = if it.func() == seq { it.children } else { (it,) }
// #set을 쓰면 그 뒤가 styled로 싸인다. 속을 본다
#let get_core(x) = if x.func() == styled { get_core(x.child) } else { x }
#let fmt_oneline(it) = { show linebreak: none; it }
// 어절이 쪼개지지 않게 한글과 이웃 글자를 붙인다
#let re_hangul = regex("[가-힣]")
// 수식 서체로 나오는 숫자 바로 뒤에 한글이 오면 len_eq만큼 띄운다
#let st_eq = state("pjh_eq", false)                       // 바로 앞이 수식인지
#let gap_num = { sym.wj; context if text.region == "KR" and text.weight in (400, "regular") and text.font != lower(font_src) { box(width: len_eq) }; sym.wj }
#let fmt_glue(t, num: false) = {
  let c = t.clusters(); let o = c.at(0); let word = c.at(0)      // word: 지금 어절. 1-1 같은 번호는 수식 서체가 아니다
  for i in range(1, c.len()) {
    let (a, b) = (c.at(i - 1), c.at(i))
    if num and b.contains(re_hangul) and word.contains(regex("(^|[^0-9-])[0-9]+([.,][0-9]+)*$")) { o; gap_num; o = "" }
    else if a.trim() != "" and b.trim() != "" and (a.contains(re_hangul) or b.contains(re_hangul)) { o += "\u{2060}" }
    o += b; word = if b.trim() == "" { "" } else { word + b }
  }
  o
}
// 밑줄: 글과 수식 아래를 끊지 않고 잇는다
#let fmt_under(b) = {
  let len_col(x) = context { let w = measure(x).width; box({ place(bottom + left, dy: -0.55mm, line(length: w, stroke: thk_under + clr_text)); x }) }
  let glued = false
  for x in get_parts(b) {
    if x == [ ] { len_col([~]); glued = false }
    else if x.has("text") {
      let words = x.text.split(" ")
      for (i, w) in words.enumerate() {
        let is_last = i == words.len() - 1
        if w != "" { if i == 0 and glued { sym.wj }; len_col(w + if not is_last { [~] }) } else if not is_last { len_col([~]) }
      }
      glued = not x.text.ends-with(" ")
    } else { if glued { sym.wj }; len_col(x); glued = true }
  }
}
// 최소 높이가 있는 가운데 맞춤 줄
#let make_row(min_h, ncol, ..cells) = block(above: 0pt, below: 0pt, grid(
  columns: (0pt, ..ncol), align: horizon, box(width: 0pt, height: min_h), ..cells))
// 컴포넌트의 겉. slot은 "body"(본문 자리에만)와 "wide"(제목 자리부터)
//   split_of  두 칸으로 나눈 것이면 그 두 칸. 박스가 첫 항목의 높이를 잴 때 읽는다
#let make_block(slot: "body", split: false, split_of: none, body) = {
  metadata((pjh: slot, split_of: split_of))
  context block(above: par.spacing, below: par.spacing, breakable: if type(split) == function { split() } else { split }, width: 100%, body)
}
// 제목 자리까지 넓힌 칸. 전체 폭을 쓰는 표가 쓴다
#let make_wide(body) = context pad(left: -st_conf.get().body_x, body)
// 원하는 곳에 넣는 회색 가로선: #comp_line
#let comp_line = { metadata((pjh: "line")); block(above: len_in, below: len_in, width: 100%, height: 0pt, rule_row) }
#let get_slot(x) = if x.func() == seq and x.children.len() > 0 and x.children.at(0).func() == metadata and type(x.children.at(0).value) == dictionary { x.children.at(0).value.at("pjh", default: none) }
// 회색 바탕을 두른 것인가: (true, 속) 또는 (false, 그대로)
#let get_fill(x) = {
  let p = get_parts(x).filter(y => y != [ ])
  if get_slot(x) == "fill" { (true, x.children.at(0).value.body) } else if p.len() == 1 and get_slot(p.at(0)) == "fill" { (true, p.at(0).children.at(0).value.body) } else { (false, x) }
}
// 칸마다 바탕을 깔 수 있는 표의 한 줄. 글의 시작선은 바탕이 없는 줄과 같다
#let make_cells(cols, fills, cells, min_h: 0pt, pad_y: 0pt) = block(above: 0pt, below: 0pt, width: 100%, pad(left: -len_fill, grid(
  columns: cols.enumerate().map(((i, w)) => if type(w) == fraction { w } else { w + if i == cols.len() - 1 { len_fill } else { len_unit } }), align: horizon,
  ..cells.enumerate().map(((i, x)) => grid.cell(fill: if fills.at(i) { clr_fill }, inset: (left: len_fill, right: if i == cols.len() - 1 and not fills.at(i) { 0pt } else { len_fill }, y: pad_y),
    grid(columns: (0pt, 1fr), align: horizon, box(width: 0pt, height: min_h), x))))))
