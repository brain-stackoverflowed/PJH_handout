// 수식을 본문에 앉힌다. 한/글 엔진이 못 읽는 식과 다른 서체는 아래의 Typst 보정으로 짠다
#import "hwpeq.typ" as hwpeq
#import "fonts.typ": *
#import "config.typ": cfg_gap
#import "tokens.typ": *

// 지수 속 분수: 한/글처럼 지수 크기(0.68배)를 그대로 쓰고 더 줄이지 않는다
#let is_styled(x) = repr(x.func()) == "styled"
#let is_supfrac(t) = {
  if type(t) != content { false }
  else if t.func() == math.frac { not is_styled(t.num) }
  else if t.has("children") { t.children.any(is_supfrac) }
  else if t.func() == math.lr { is_supfrac(t.body) }
  else if t.func() == math.root { is_supfrac(t.radicand) }
  else { false }
}
// 분수선에서 분자와 분모의 글줄까지, 그리고 분모를 밑의 글줄 위로 올리는 양. 한/글 수식에서 잰 값
#let len_fracgap = (up: 0.213em, down: 0.807em, lift: 0.5em)
// 연립식의 한 줄: 분수를 크게 쓰고, & 자리는 띄운다
#let fmt_case(x) = math.display(if x.has("children") { x.children.map(y => if repr(y.func()) == "align-point" { h(1.0001em) } else { y }).join() } else { x })
// 위첨자(t)나 아래첨자(b)가 바로 들어 있는가
#let has_script(x, slot) = if type(x) != content { false } else if x.func() == math.attach { x.at(slot, default: none) != none } else if x.has("children") { x.children.any(y => has_script(y, slot)) } else { false }
#let has_frac(x) = if type(x) != content { false } else if x.func() == math.frac { true } else if x.has("children") { x.children.any(has_frac) } else { false }
// 분수선이 분자와 분모보다 양옆으로 긴 만큼
#let pad_frac = h(0.15em)
#let is_padded(x) = x.has("children") and x.children.len() > 0 and x.children.at(0).func() == h
#let make_strut(up, down) = box(width: 0pt, height: up + down, baseline: down)
#let fmt_supfrac(t, gap) = {
  if t.func() == math.frac { math.frac(math.script({ pad_frac; make_strut(0em, gap.up); t.num; pad_frac }), math.script({ pad_frac; make_strut(gap.down, gap.lift); t.denom; pad_frac })) }
  else if t.has("children") { t.children.map(x => fmt_supfrac(x, gap)).join() }
  else if t.func() == math.lr { math.lr(fmt_supfrac(t.body, gap)) }
  else if t.func() == math.root { let f = t.fields(); let inner = f.remove("radicand"); math.root(f.at("index", default: none), fmt_supfrac(inner, gap)) }
  else { t }
}
// 지수와 첨자 속의 +, -, = 앞뒤를 띄운다. 맨 앞의 부호는 붙인다
#let is_sign(x) = x.has("text") and x.text in ("+", "−", "-", "=", "×")
#let is_loose(t) = t.has("children") and not t.children.any(x => x.func() == h) and t.children.slice(1).any(is_sign)
#let fmt_loose(t) = {
  let parts = t.children.filter(x => x != [ ])
  for (i, x) in parts.enumerate() { if i > 0 and is_sign(x) { h(0.15em); x; h(0.15em) } else { x } }
}
// 지수 속 분수가 있는 식인가
#let has_supfrac(b) = {
  if type(b) != content { false }
  else if b.func() == math.attach { let t = b.at("t", default: none); (t != none and (is_supfrac(t))) or has_supfrac(b.base) }
  else if b.has("children") { b.children.any(has_supfrac) }
  else if b.func() in (math.lr, math.root, math.sqrt) { has_supfrac(b.at("body", default: b.at("radicand", default: none))) }
  else { false }
}
// 문장 속 식이 6mm 줄보다 크면 줄을 3mm씩 늘려 격자에 맞춘다. 눌러 넣지 않는다
#let fit_line(it) = context {
  if type(text.top-edge) != length { return it }
  let line_up = text.top-edge.to-absolute(); let line_dn = -text.bottom-edge.to-absolute()
  if line_up + line_dn < 4.9mm { return it }   // 그래프 라벨처럼 낮은 줄은 늘리지 않는다
  let big = 80pt
  let meas = measure(box(it)).height
  let down = calc.max(0pt, measure(box({ box(height: big, width: 0pt); box(it) })).height - big)
  let up = meas - down
  let grow(over) = calc.ceil(calc.max(0pt, over) / 3mm - 0.02) * 3mm
  let add_up = if up > line_up + 0.3pt { grow(up + 1pt - line_up) } else { 0pt }; let add_dn = if down > line_dn + 0.3pt { grow(down - line_dn) } else { 0pt }
  let wid = measure(box(it)).width
  let slight = down > line_dn + 0.3pt and down <= line_dn + 2.8pt and wid < 60mm
  if slight { add_dn = 0pt; box(width: wid, height: up + line_dn, baseline: line_dn, place(top + left, box(it))) } else { it }
  if add_up > 0pt or add_dn > 0pt { sym.wj; make_strut(line_up + add_up, line_dn + add_dn) }
}
#let set_extra(val, body) = if val.at("extra", default: 0em) == 0em { body } else { context { set text(stroke: val.extra + text.fill); body } }
#let set_math(val, gap: cfg_gap, body) = {
  show math.equation: set text(font: val.face, size: val.size, weight: val.wght, features: if val.tight_sup { ("ssty": 0) } else { (:) })
  show math.primes: set text(features: if val.tight_sup { ("ssty": 1) } else { (:) })
  show math.equation: it => {
    show regex("[a-z]{2,}|[A-Z]{2,}"): c => if val.at("name_face", default: none) == none { c } else { text(font: val.name_face, c) }
    show regex("[가-힣]+"): set text(stroke: none)
    let inline = not it.block and not is_styled(it.body)
    let txt = if val.at("engine", default: none) == none { none } else { hwpeq.to_script(it) }
    if txt != none {
      let eq = hwpeq.math_any(txt, face: (val.engine, val.face, "Pretendard"), extra: val.extra / 1em, size: 1em, gap: gap)
      return if it.block { block(width: 100%, if it.numbering == none { align(center, eq) } else { grid(columns: (15mm, 1fr, 15mm), align: horizon, [], align(center, eq), align(right, text(fill: clr_sub, counter(math.equation).display(it.numbering)))) }) } else if inline { fit_line(eq) } else { eq }
    }
    let gap_frac = len_fracgap
    // 다른 수식 서체는 분수선 틈이 좁아 조금 보탠다
    if not val.face.starts-with("PJH Suneung Math") { gap_frac = (up: gap_frac.up + 0.08em, down: gap_frac.down + 0.08em, lift: gap_frac.lift) }
    show math.attach: a => {
      let f = a.fields(); let changed = false; let base = f.remove("base")
      for slot in ("t", "b") {
        let t = f.at(slot, default: none)
        if t == none { continue }
        if is_supfrac(t) { t = fmt_supfrac(t, gap_frac); changed = true }
        if val.tight_sup and is_loose(t) { t = fmt_loose(t); changed = true }
        f.insert(slot, t)
      }
      if changed { math.attach(base, ..f) } else { a }
    }
    // 분수: 문장 속에서도, 분수 속에서도 줄이지 않는다. 지수나 첨자가 들면 분수선에서 그만큼 떨어뜨린다
    show math.frac: x => {
      if not val.tight_sup or is_styled(x.num) or is_padded(x.num) { x }
      else if not val.face.starts-with("PJH Suneung Math") { math.frac({ pad_frac; x.num; pad_frac }, { pad_frac; x.denom; pad_frac }) }
      else {
        let up = has_script(x.num, "b"); let down = has_script(x.denom, "t")
        math.frac(math.display({ pad_frac; make_strut(0.666em, if has_frac(x.num) { 0.91em } else if up { 0.444em } else { 0em }); x.num; pad_frac }), math.display({ pad_frac; make_strut(if down { 0.897em } else { 0.666em }, 0em); x.denom; pad_frac }))
      }
    }
    show math.cases: c => if val.face.starts-with("PJH Suneung Math") and c.children.len() > 0 and not is_styled(c.children.at(0)) { math.cases(gap: 0.55em, ..c.children.map(fmt_case)) } else { c }
    show math.op: o => if val.face.starts-with("PJH Suneung Math") and o.at("limits", default: false) and o.text.has("text") and o.text.text == "lim" { math.class("large", { set text(size: 1.2em); make_strut(0pt, 0.17em); let nf = val.at("name_face", default: none); if nf == none { "lim" } else { text(font: nf, "lim") } }) } else { o }
    if inline and val.face.starts-with("PJH Suneung Math") { fit_line({ set text(size: 1em / (val.size / 1em)); set_extra(val, math.equation(block: false, math.display(it.body))) }) } else if inline { fit_line(set_extra(val, it)) } else { set_extra(val, it) }
  }
  body
}
#let set_digit(val, body) = text(font: val.face, size: val.size, weight: val.wght, set_extra(val, body))
