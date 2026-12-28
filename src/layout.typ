// 원고를 읽어 제목, 글, 항목, 컴포넌트를 쪽에 놓는다
#import "tokens.typ": *
#import "text.typ": *
#import "math.typ": *

// 소주제 앞의 번호: 1-1, 1.2, 1.2.3, 1., 제1절, 1강, Ⅱ
#let re_num = regex("^(\d+(?:[-.]\d+)+\.?|\d{1,2}\.|제\s?\d+\s?[장절강부회]|\d{1,2}[장절강부회]|[ⅠⅡⅢⅣⅤⅥⅦⅧⅨⅩ]+\.?)(?:\s+|$)")
#let show_h1(it) = context {
  let s = st_conf.get()
  text(..fmt_line(18pt, lead: 9mm), weight: 700, fill: s.ink, tracking: -0.01em, if s.stacked { fmt_oneline(it.body) } else { it.body })
}
#let show_h2(it) = context {
  let s = st_conf.get()
  let parts = get_parts(it.body)
  let mark = parts.find(is_mark)
  let parts = parts.filter(x => not is_mark(x))
  let (num, name) = (none, parts.join())
  if parts.len() > 0 and parts.at(0).has("text") {
    let m = parts.at(0).text.match(re_num)
    if m != none {
      num = m.captures.at(0)
      name = {
        parts.at(0).text.slice(m.end)
        let rest = parts.slice(1)
        if rest.len() > 0 and rest.at(0) == [ ] and m.end == parts.at(0).text.len() { rest = rest.slice(1) }
        rest.join()
      }
    }
  }
  let badge = if mark != none { h(2.5mm); box(baseline: -0.6mm, height: 4.2mm, stroke: thk_box + s.accent, inset: (x: 1.5mm), text(..fmt_line(8pt, lead: 4.2mm), fill: s.ink, mark.value.mark)) }
  text(..fmt_line(12pt), weight: 700, {
    if num != none { text(fill: s.accent, num + badge); if s.stacked { h(2.5mm) } else { linebreak() } }
    if s.stacked { fmt_oneline(name) } else { name }
  })
}
// 본문 자리에 들어가는 작은 제목
#let show_h3(it) = block(above: 0pt, below: len_in, sticky: true, text(weight: 700, it.body))
// 제목 칸과 본문 칸을 한 행에 놓는다
#let make_head(gap_up, title, body) = context {
  let s = st_conf.get()
  let lft = s.body_x
  let is_wide = not s.stacked and measure(title).width > len_head + 0.2mm and get_core(title).depth == 1
  if body == none {
    block(above: gap_up, below: 0pt, sticky: true, width: 100%, pad(left: -lft, title))
  } else if s.stacked or is_wide {
    block(above: gap_up, below: 0pt, sticky: true, width: 100%, pad(left: -lft, title))
    block(above: if is_wide { len_gap } else { len_in }, below: 0pt, width: 100%, body)
  } else {
    block(above: gap_up, below: 0pt, width: 100%, pad(left: -lft, grid(columns: (len_head, len_body), column-gutter: len_unit, title, body)))
  }
}
// 원고를 읽어 덩어리로 묶고, 덩어리 사이의 간격을 정한다
#let build(body) = {
  let kind(x) = {
    let x = get_core(x)
    let f = x.func()
    if f == heading { if x.depth > 2 { "h3" } else { "title" } } else if f == raw and x.block { "body" } else if f == parbreak { "blank" } else if f == pagebreak { "page" }
    else if f in (enum.item, enum) { "enum" } else if f in (terms.item, terms) { "terms" } else if f in (list.item, list) { "list" }
    else if f in (block, image, grid, table, figure, pad, stack, quote, align, columns, outline, bibliography, rect) { "body" }
    else { let z = get_slot(x); if z != none { z } else { "text" } }
  }
  let unroll(b) = get_parts(b).map(x => if x.func() == styled { unroll(x.child).map(y => styled(y, x.styles)) } else if x.func() == seq and get_slot(x) == none { unroll(x) } else { (x,) }).flatten()
  let groups = ()                       // (종류, 내용들)
  let joined = false
  for x in unroll(body) {
    let k = kind(x)
    if k == "blank" { if groups.len() == 0 or groups.last().at(0) == "text" { joined = false }; continue }
    if get_core(x) == [ ] and (groups.len() == 0 or groups.last().at(0) != "text" or not joined) { continue }
    if groups.len() > 0 and groups.last().at(0) == k and ((k == "text" and joined) or k in ("enum", "terms", "list")) { groups.last().at(1).push(x) }
    else { groups.push((k, (x,))) }
    joined = true
  }
  let groups = groups.map(((k, a)) => (k, a.join()))
  let prose(b) = { set par(spacing: len_in); b }
  let prev = ""
  let i = 0
  while i < groups.len() {
    let (k, b) = groups.at(i)
    let next_kind(j) = if j < groups.len() { groups.at(j).at(0) } else { "" }
    // 글 바로 뒤의 항목은 3mm로 붙는다
    let read_at(j) = if next_kind(j) == "h3" and next_kind(j + 1) in ("text", "enum", "terms", "list") { let (r, n) = read_at(j + 1); (prose({ groups.at(j).at(1); r }), n + 1) } else if next_kind(j) == "text" and next_kind(j + 1) in ("enum", "list") { (prose({ groups.at(j).at(1); parbreak(); groups.at(j + 1).at(1) }), 2) } else { (groups.at(j).at(1), 1) }
    if k == "title" {
      let gap_up = if get_core(b).depth == 2 and prev == "unit" { len_gap } else { len_sect }
      let takes = if get_core(b).depth == 1 { ("text",) } else { ("text", "h3", "enum", "terms", "list", "body") }
      if next_kind(i + 1) in takes { let (r, n) = read_at(i + 1); make_head(gap_up, b, r); i += 1 + n; prev = "text" }
      else { make_head(gap_up, b, none); i += 1; prev = if get_core(b).depth == 1 { "unit" } else { "title" } }
    } else if k == "line" { block(above: len_gap, below: len_gap, width: 100%, draw_sep); i += 1; prev = k
    } else if k in ("text", "h3") {
      let (r, n) = read_at(i)
      block(above: len_gap, below: 0pt, width: 100%, r); i += n; prev = "text"
    } else { b; i += 1; prev = k }
  }
}

// ───────── 3. 항목과 식 ─────────
#let is_eq(b) = {
  let parts = get_parts(b).filter(x => x != [ ])
  parts.len() > 0 and parts.at(0).func() == math.equation and (parts.len() == 1 or parts.at(1).func() == linebreak)
}
#let split_eq(b) = {
  let parts = get_parts(b); let i = parts.position(x => x.func() == linebreak)
  if i == none { (b, none) } else { (parts.slice(0, i).filter(x => x != [ ]).join(), parts.slice(i + 1).join()) }
}
// 한 줄을 차지하는 식은 분수를 크게 쓴다
#let fmt_bigfrac(c) = fmt_case(c)
#let fmt_bigeq(c) = if c.func() == math.cases { math.cases(gap: 0.55em, ..c.children.map(fmt_bigfrac)) } else if c.has("children") { c.children.map(fmt_bigeq).join() } else { c }
#let set_bigeq(b) = get_parts(b).map(x => if x.func() == math.equation { math.equation(block: false, math.display(fmt_bigeq(x.body))) } else { x }).join()
#let make_eqrow(num, eq) = context {
  let big = math.equation(block: false, math.display(fmt_bigeq(eq.body)))
  let h = measure(big).height
  let min_h = if has_supfrac(eq.body) and h > 9mm { calc.max(12mm, h + len_in) } else if h > 13mm { 0mm } else if h > 6.2mm { 12mm } else { 9mm }
  // 번호는 식의 글줄 가운데에 맞춘다
  let drops = { let down = measure(box({ box(height: 60pt, width: 0pt); big })).height - 60pt; (h - 2 * down) / 2 - 3.5pt }
  make_row(min_h, (len_unit, auto), move(dy: drops, num), big)
}
// 항목 속에 다시 목록이 오면 사이를 벌리지 않는다
#let fmt_item(b) = if get_parts(b).any(x => x.func() in (list.item, enum.item)) { set par(spacing: 0pt); b } else { b }
#let show_enum(it, start: 1) = {
  let n = if it.start == auto { start } else { it.start }
  let all_eq = it.children.all(x => is_eq(x.body))
  chk_rule(it.children.len() > 5, "항목은 5개까지입니다. 표나 소주제로 나누세요")
  for (i, x) in it.children.enumerate() {
    let k = if x.at("number", default: auto) in (auto, none) { n + i } else { x.number }
    if i == 0 { n = k }
    let mark_n = numbering("①", k)
    if all_eq {
      let (eq, glued) = split_eq(x.body)
      make_eqrow(mark_n, eq)
      if glued != none { block(above: 0pt, below: 0pt, pad(left: len_unit, glued)) }
    } else {
      block(above: 0pt, below: 0pt, breakable: false, grid(columns: (len_unit, 1fr), mark_n, fmt_item(x.body)))
    }
  }
}
#let show_list(it) = for x in it.children {
  block(above: 0pt, below: 0pt, breakable: false, grid(columns: (len_unit, 1fr), text(fill: clr_sub)[•], fmt_item(x.body)))
}
// 단계. start는 첫 번호, sep이 false면 사이 선을 긋지 않는다
#let show_terms(it, start: 1, sep: true) = {
  for (i, x) in it.children.enumerate() {
    if i > 0 and sep { draw_sep }
    make_row(12mm, (75mm, len_unit, 1fr), grid(columns: (len_unit, 1fr), align: horizon, numbering("①", start + i), set_bigeq(x.term)), [], text_small(x.description))
  }
}

// #comp_line으로 나뉜 본문을 층층이 놓는다. 번호는 선을 넘어 이어진다
//   edge: 처음과 끝에도 3mm를 두는가   sep: 단계 사이의 선을 저절로 긋는가
#let make_rows(body, edge: true, sep: true, pad_y: auto) = {
  let segs = ((),)
  for x in get_parts(body) { if get_slot(x) == "line" { segs.push(()) } else { segs.last().push(x) } }
  let (nt, ne) = (0, 0)
  for (i, a) in segs.enumerate() {
    let parts = a.filter(x => x != [ ] and x.func() != parbreak)
    // 글이나 그림으로 된 본문은 위아래 3mm를 둔다
    let prose = parts.any(x => x.func() in (text, list.item) or (x.func() == enum.item and not is_eq(x.body)))
    let gap = if pad_y != auto { pad_y } else if prose { len_in } else { 0mm }
    let (t0, e0) = (nt + 1, ne + 1)
    if i > 0 { draw_sep }
    block(above: 0pt, below: 0pt, width: 100%, inset: (top: if i > 0 or edge { gap } else { 0mm }, bottom: if i < segs.len() - 1 or edge { gap } else { 0mm }), {
      show terms: it => make_block(split: it.children.len() > 5, show_terms(it, start: t0, sep: sep))
      show enum: it => make_block(split: it.children.len() > 5, show_enum(it, start: e0))
      a.join()
    })
    nt += parts.filter(x => x.func() == terms.item).len(); ne += parts.filter(x => x.func() == enum.item).len()
  }
}
