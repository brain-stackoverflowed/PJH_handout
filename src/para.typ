// para_: 문단 블록과 노트
// 모양은 para_base 하나에만 정하고, 나머지 이름은 모두 물려받는다
#import "tokens.typ": *
#import "text.typ": *
#import "comp.typ": get_left
#import "layout.typ": show_h2

// 층: 1 먼저 읽는 것, 2 본문, 3 필요할 때 읽는 것
#let para_lv = (
  "1": b => text(..fmt_line(12pt, lead: 7mm), weight: 600, b),
  "2": b => b,
  "3": b => text_small(b),
)
// 노트의 글. 머리말은 없어도 된다
#let make_memo(head, body) = context {
  if head != none { block(above: 0pt, below: 0pt, text(..fmt_line(8pt), weight: 700, fill: st_conf.get().ink, head)) }
  if body != none { block(above: 0pt, below: 0pt, text_small(body)) }
}
//   level   1, 2, 3
//   indent  들여쓰는 칸 수. 한 칸은 5mm, 0.5는 반 칸
//   mid     true면 가운데에 놓는다
//   bar     문단 왼쪽의 세로줄: none, "line"(회색), "point"(포인트 색)
//   fill    true면 회색 바탕
//   head    노트의 머리말
//   note    문단에 다는 노트
//   at      노트의 자리: "left"(제목 칸), "below"
#let para_base(level: 2, indent: 0, mid: false, bar: none, fill: false, head: none, note: none, at: "left", body) = {
  if str(level) not in para_lv { panic("level은 1, 2, 3 가운데 하나입니다") }
  if at not in ("left", "below") { panic("at은 left, below 가운데 하나입니다. 오른쪽 노트는 #para_right를 쓰세요") }
  let has_note = head != none or note != none
  make_block(slot: if has_note and at == "left" { "wide" } else { "body" }, split: true, context {
    let s = st_conf.get()
    let memo = make_memo(head, note)
    let clr = if bar == "point" { s.accent } else { clr_line }
    let core = { set par(spacing: len_in); if mid { set align(center); (para_lv.at(str(level)))(body) } else { (para_lv.at(str(level)))(body) } }
    let core = block(above: 0pt, below: 0pt, width: 100%, fill: if fill { clr_fill }, inset: if fill { (y: len_in / 2) } else { 0pt },
      stroke: if bar != none { (left: (if bar == "point" { thk_bar } else { thk_box }) + clr) }, outset: (left: if fill { len_fill } else if bar != none { len_barflow } else { 0pt }), core)
    let whole = if not has_note { core }
      else if at == "below" { stack(spacing: 1.5mm, core, pad(left: len_unit, memo)) }
      else if s.stacked { stack(spacing: 1.5mm, memo, core) }
      else { pad(left: -get_left(s), grid(columns: (get_left(s) - len_unit, 1fr), column-gutter: len_unit, memo, core)) }
    pad(left: len_unit * indent, whole)
  })
}
// 위계
#let para_main = para_base.with(level: 1)
#let para_sub = para_base.with(level: 3, indent: 1)
// 자리
#let para_mid = para_base.with(mid: true)
#let para_half = para_base.with(indent: 0.5)
// 노트
#let para_side = para_base.with(bar: "point", at: "left")
// 오른쪽 노트: 본문의 폭과 자리를 건드리지 않고 오른쪽 여백에 놓는다
//   #para_right(head: [머리말], note: [노트])[본문]
//   wid  노트의 폭. 그냥 두면 여백만 쓰고(한 줄에 다섯 자쯤), 크게 주면 본문 쪽으로 넓어진다. 본문 오른쪽이 빈 곳에서만 쓴다
#let len_edge = 4mm      // 종이 끝에서 비우는 폭
#let len_side = 2mm      // 본문과 노트 사이
#let para_right(head: none, note: none, wid: auto, level: 2, body) = make_block(context {
  let s = st_conf.get()
  let w = if wid == auto { s.margin_x - len_edge - len_side } else { wid }
  let memo = block(width: w, align(left, { set text(..fmt_line(8pt, lead: 4.5mm))
    if head != none { text(weight: 700, fill: s.ink, head); linebreak() }
    text(fill: clr_sub, note) }))
  place(top + right, dx: s.margin_x - len_edge, dy: 0.75mm, memo)
  grid(columns: (0pt, 1fr), box(width: 0pt, height: measure(memo).height), { set par(spacing: len_in); (para_lv.at(str(level)))(body) })
})
#let para_memo = para_base.with(level: 3, bar: "line", indent: 0.5)
#let para_fill = para_base.with(fill: true)

// 유도처럼 필요할 때 읽는 문단. 반 칸 들이고 얇은 선을 둔다
#let para_why = para_base.with(level: 3, indent: 0.5, bar: "line")

// ── 왼쪽 칸: 큰 제목과 작은 노트만 둔다 ──
// 소소주제 제목 아래에 다는 노트. 제목 바로 뒤의 여는 글을 감싼다
//   #para_open[노트][여는 글]
#let para_open(note, body) = make_block(context {
  let s = st_conf.get()
  let past = query(selector(heading.where(level: 2)).before(here()))
  let memo = block(width: len_head, text_small(note))
  let y = if s.head == "위" { 0mm } else if past.len() > 0 { measure(block(width: len_head, show_h2(past.last()))).height } else { 0mm } + 1.5mm
  if s.stacked { memo; body } else {
    place(top + left, dx: -s.body_x, dy: y, memo)
    grid(columns: (0pt, 1fr), box(width: 0pt, height: y + measure(memo).height), { set par(spacing: len_in); body })
  }
})

// ── 맥락의 나무 ──
// 기둥은 왜 다음 것이 필요한지 잇는 문장, 가지는 박스와 본문, 잎은 보이면 바로 떠올릴 것
//   #para_stem[기둥 문장][딸린 것]            딸린 것을 한 칸 들이고 얇은 선으로 묶는다
//   #para_tree[ #para_stem[…][…] … ]          기둥들을 굵은 줄 하나에 단다
//   #para_leaf[보이는 것][떠올릴 것][가지]    박스 안에서도 쓴다
#let len_leaf = len_col * 2
#let st_tree = state("pjh_tree", false)
#let para_tree(body) = { metadata((pjh: "wide")); st_tree.update(true); context {
  let s = st_conf.get()
  block(above: len_gap, below: 0pt, width: 100%, breakable: true, stroke: (left: thk_head + s.accent), outset: (left: s.body_x), { set par(spacing: len_gap); body })
}; st_tree.update(false) }
#let para_stem(head, body) = { metadata((pjh: "wide")); context {
  let s = st_conf.get()
  let name = text(..fmt_line(12pt), weight: 700, head)
  let r = 1.5mm
  if st_tree.get() {
    block(above: len_gap * 1.5, below: 0pt, width: 100%, breakable: false, sticky: true, pad(left: -s.body_x, { place(top + left, dx: -r, dy: len_in - r, circle(radius: r, fill: white, stroke: thk_head + s.accent)); pad(left: len_unit, name) }))
    block(above: len_gap, below: 0pt, width: 100%, breakable: true, { set par(spacing: len_gap); body })
  } else {
    block(above: len_sect, below: 0pt, width: 100%, sticky: true, pad(left: -s.body_x, name))
    block(above: len_in, below: 0pt, width: 100%, breakable: true, stroke: (left: thk_box + clr_line), outset: (left: s.body_x), { set par(spacing: len_gap); body })
  }
} }
#let para_leaf(see, think, body) = make_block(context {
  let s = st_conf.get()
  let line = if st_tree.get() { 1mm + s.accent } else { thk_box + clr_line }
  let leaf = { block(above: 0pt, below: 0pt, text(..fmt_line(8pt, lead: 5mm), fill: clr_sub, see)); block(above: 0pt, below: 0pt, text_key(think)) }
  pad(y: 1.5mm, grid(columns: (1fr, len_unit, len_leaf), align: horizon, body, [],
    if st_tree.get() { block(width: 100%, stroke: (left: line), inset: (left: len_in), leaf) } else { grid.cell(stroke: (left: line), inset: (left: len_in, y: 0.5mm), leaf) }))
})
