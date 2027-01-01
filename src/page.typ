// page_: 바탕 쪽, 표지, 쪽 나눔, 두 단
#import "tokens.typ": *
#import "config.typ": *
#import "fonts.typ": *
#import "math.typ": *
#import "text.typ": *
#import "layout.typ": *

#let page_base(subject: "", unit: "", paper: "A4", logo: cfg_logo, digits: "body", mathfont: font_default, mathgap: cfg_gap, head: cfg_head, accent: cfg_accent, ink: cfg_ink, lang: "ko", strict: false, new_page: false, body) = {
  let font_val = get_font(mathfont)
  let sheet = paper_table.at(paper, default: none)
  if sheet == none { panic("paper는 A4, B5, A5 가운데 하나입니다") }
  if head not in ("옆", "위") { panic("head는 \"옆\", \"위\" 가운데 하나입니다") }
  let page_w = sheet.cols * (len_col + len_unit) - len_unit
  let margin_x = (sheet.wid - page_w) / 2
  let stacked = sheet.cols < 7
  let s = (page_w: page_w, margin_x: margin_x, stacked: stacked, body_x: if stacked { page_w - len_body } else { len_head + len_unit }, accent: accent, ink: ink, page_h: calc.floor((sheet.hgt - 69mm) / len_line) * len_line, logo: logo, lang: lang, strict: strict, head: head)
  let page_h = calc.floor((sheet.hgt - 69mm) / len_line) * len_line
  set document(title: unit)
  set page(width: sheet.wid, height: sheet.hgt,
    margin: (left: margin_x + s.body_x, right: margin_x, top: 33mm, bottom: sheet.hgt - 33mm - page_h),
    background: context {
      chk_font(font_val.face)
      if font_val.at("engine", default: none) != none { chk_font(font_val.engine) }
      if font_val.at("name_face", default: none) != none { chk_font(font_val.name_face) }
      chk_font(font_body)
      set text(region: "XX", ..fmt_line(9.5pt, lead: 5mm))
      place(top + left, dx: margin_x, dy: 17mm, box(width: page_w, { text(weight: 700, subject); h(2.5mm); text(fill: clr_sub, unit); h(1fr); text(..fmt_line(12pt, lead: 5mm), weight: 800, fill: clr_logo, tracking: -0.02em, logo) }))
      place(top + left, dx: margin_x, dy: 24mm, rect(width: page_w, height: thk_head, fill: accent))
      let p = here().page()
      let names = query(heading).filter(h => h.location().page() == p and h.outlined)
      let names = if names.any(h => h.level == 2) { names.filter(h => h.level == 2) } else { names }
      // 새 소주제가 없는 쪽에는 이어지는 소주제를 적는다
      if names.len() == 0 { let past = query(heading.where(level: 2, outlined: true)).filter(h => h.location().page() < p); if past.len() > 0 { names = (past.last(),) } }
      let info = text_small(names.map(h => fmt_oneline(get_parts(h.body).filter(x => not is_mark(x)).join())).join(" · "))
      let num = text(..fmt_line(9.5pt), fill: clr_sub)[#p/#counter(page).final().at(0)]
      place(bottom + left, dx: margin_x, dy: -20mm, box(width: page_w, if calc.odd(p) { info; h(1fr); num } else { num; h(1fr); info }))
    })
  set text(font: font_body, lang: lang, region: "KR", fill: clr_text, weight: 400, hyphenate: false, ..fmt_line(9.5pt))
  set par(leading: 0pt, spacing: len_gap, justify: false, linebreaks: "simple")
  // 줄바꿈은 어절 단위. 수식 뒤의 조사도 떼지 않는다
  // 본문 속 숫자는 수식과 같은 서체. 제목과 라벨(굵은 글자), 찾아가는 번호는 그대로 둔다
  if digits not in ("math", "body") { panic("digits는 math, body 가운데 하나입니다") }
  show regex("[0-9]+-[0-9]+|[0-9]+([.,][0-9]+)*"): it => context if digits == "math" and not it.text.contains("-") and text.region == "KR" and text.weight in (400, "regular") and text.font != lower(font_src) { st_eq.update(false); set_digit(font_val, it) } else { st_eq.update(false); it }
  show regex("[^\u{2060}\n]*[가-힣][^\u{2060}\n]*"): it => fmt_glue(it.text, num: digits == "math")
  // 수식 뒤에는 len_eq만큼 틈을 두고, 문장 부호가 바로 붙으면 그 틈을 거둔다
  show regex("^[,.:;!?)\]]"): it => context { if st_eq.get() { sym.wj; h(-len_eq) }; st_eq.update(false); it }
  show strong: it => { st_eq.update(false); text(weight: 700, it.body); sym.wj }
  show: set_math.with(font_val, gap: mathgap)
  show math.equation.where(block: false): it => { it; sym.wj; box(width: len_eq); sym.wj; st_eq.update(true) }
  show heading.where(level: 1): show_h1
  show heading.where(level: 2): show_h2
  show heading: it => if it.level > 3 { panic("제목은 =, ==, ===까지 씁니다") } else { it }
  show heading.where(level: 3): show_h3
  show emph: it => { fmt_under(it.body); sym.wj }
  show enum: it => make_block(split: it.children.len() > 5, show_enum(it))
  show terms: it => make_block(split: it.children.len() > 5, show_terms(it))
  show list: it => make_block(split: it.children.len() > 5, { chk_rule(true, "‘-’ 목록은 #diag_tree와 #diag_nest 안에서만 씁니다. 항목은 +로 쓰세요"); show_list(it) })
  // Typst 기본 요소: 표, 그림, 코드, 인용, 각주, 링크
  set table(stroke: (x, y) => if y > 0 { (top: thk_row + clr_line) }, inset: (left: 0mm, right: len_unit, y: 1.5mm), align: left + horizon)
  show table.cell.where(y: 0): set text(weight: 600)
  set math.equation(supplement: if lang == "ko" { [식] } else { auto })
  set figure(gap: len_in)
  show figure: set align(left)
  show figure.where(kind: table): set figure.caption(position: top)
  show figure.caption: it => text_small({ text(weight: 600, { it.supplement; [ ]; context it.counter.display(it.numbering) }); h(1.5mm); it.body })
  show raw: set text(font: ("DejaVu Sans Mono", font_body), size: 8pt, region: "XX")
  show raw.where(block: true): it => block(width: 100%, fill: clr_fill, inset: len_in, { set text(top-edge: 0.8em, bottom-edge: -0.2em); set par(leading: 0.6em); it })
  show quote.where(block: true): it => block(width: 100%, inset: (left: len_unit), { text_orig(it.body); if it.attribution != none { parbreak(); text_small(it.attribution) } })
  show footnote.entry: set text(..fmt_line(8pt, lead: 4.5mm), fill: clr_sub)
  show link: set text(fill: ink)
  st_conf.update(s)
  build(new_page: new_page, body)
}
#let page_cover(num, title, desc) = { metadata((pjh: "page")); context {
  let s = st_conf.get()
  page(fill: s.accent, margin: 0mm, background: none, {
    set text(fill: white)
    let x = s.margin_x + s.body_x
    place(top + left, dx: s.margin_x, dy: 33mm, text(size: 72pt, weight: 700, tracking: -0.02em, top-edge: 0.88em, bottom-edge: -0.12em, num))
    place(top + left, dx: if s.stacked { x + 50mm } else { x }, dy: 33mm, stack(spacing: len_in, text(..fmt_line(18pt, lead: 9mm), weight: 700, title), desc))
    place(bottom + left, dx: x, dy: -20mm, text(..fmt_line(12pt), weight: 800, tracking: -0.02em, s.logo))
  })
} }
#let page_break = pagebreak(weak: true)
#let page_split(lft, rgt) = make_block(split_of: (lft, rgt), {
  let has_img = get_parts(lft).any(x => x.func() == image) or get_parts(lft).filter(x => x != [ ] and x.func() != parbreak).all(x => x.func() != enum.item and x.func() != text)
  block(above: 0pt, below: 0pt, inset: if has_img { (top: len_in) } else { (y: 1.5mm) }, context {
    // 두 칸의 첫 항목은 글줄을 맞춘다
    let (a, b) = (get_lead(lft), get_lead(rgt))
    let gap = if has_img or a == none or b == none { 0mm } else { a - b }
    grid(columns: (55mm, 55mm), column-gutter: len_unit * 2, pad(top: calc.max(0mm, -gap), lft), pad(top: calc.max(0mm, gap), rgt))
  })
})
