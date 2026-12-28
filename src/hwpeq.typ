// 한/글 수식 엔진(hwpeq.wasm)을 Typst에서 쓰는 연결부. 다른 원고에서 이것만 따로 써도 된다
//   #import "hwpeq.typ": *
//   #show: show_hwpeq                → 본문의 $...$가 모두 한/글 조판으로 나온다
//   #math_hwp("{a} over {b}")        → 한/글 수식 스크립트
//   #math_tex(`\frac{a}{b}`)         → LaTeX
#let _wasm = plugin("hwpeq.wasm")
// 뒤의 서체는 HyhwpEQ에 없는 기호(∈, ∥, ⟨ 등)와 한글에 쓴다
#import "config.typ": cfg_eq
#let font_stack = (cfg_eq, "PJH Suneung Math Mid", "Pretendard")
#let _draw(src, face, extra, fn) = {
  let rows = str(fn(bytes(src))).split("\n")
  let head = rows.at(0).split(" ")
  let (w, u, d) = head.slice(0, 3).map(float)
  let inner = {
    for s in rows.slice(1) {
      let a = s.split(" ")
      // o: 지수와 첨자의 작은 크기용 글자. PJH Open EQ일 때만 쓰고, 다른 서체는 뒤에 붙은 g를 쓴다
      if a.at(0) == "o" {
        if type(face) == array and face.at(0) == "PJH Open EQ" {
          let (x, y, sx) = a.slice(5, 8).map(float)
          place(top + left, dx: x * 1em, dy: (u - y) * 1em, text(font: "PJH Suneung Math Mid", size: 1em * sx, top-edge: "baseline", bottom-edge: "baseline", script: "math", features: ("ssty": int(a.at(2))), stroke: if extra > 0 { extra * 1em / sx + text.fill } else { none }, str.from-unicode(int(a.at(1)))))
          continue
        }
        a = a.slice(3)
      }
      if a.at(0) == "g" {
        let (x, y, sx, sy, k) = a.slice(2, 7).map(float)
        let bold_w = extra + if a.len() > 7 { 0.03 } else { 0 }
        let t = text(font: face, size: 1em * sx, top-edge: "baseline", bottom-edge: "baseline", fallback: true, features: (:),
          stroke: if bold_w > 0 { bold_w * 1em / sx + text.fill } else { none }, str.from-unicode(int(a.at(1))))
        if calc.abs(sy / sx - 1) > 0.004 { t = scale(x: 100%, y: sy / sx * 100%, origin: left + top, t) }
        if k != 0 { t = skew(ax: -calc.atan(k), origin: left + top, t) }
        place(top + left, dx: x * 1em, dy: (u - y) * 1em, t)
      } else if a.at(0) == "r" {
        let (x, y, rw, h) = a.slice(1, 5).map(float)
        if rw >= h { h += extra } else { rw += extra }
        place(top + left, dx: x * 1em, dy: (u - y) * 1em, if rw >= h { line(length: rw * 1em, stroke: h * 1em + text.fill) } else { place(dx: rw / 2 * 1em, dy: -h / 2 * 1em, line(angle: 90deg, length: h * 1em, stroke: rw * 1em + text.fill)) })
      } else if a.at(0) == "l" {
        let (x1, y1, x2, y2, h) = a.slice(1, 6).map(float)
        place(top + left, line(start: (x1 * 1em, (u - y1) * 1em), end: (x2 * 1em, (u - y2) * 1em), stroke: (h + extra) * 1em + text.fill))
      }
    }
  }
  box(width: w * 1em, height: (u + d) * 1em, baseline: d * 1em, inner)
}
#let _layout(src, face, extra, size, fn) = context { set text(size: size, tracking: 0pt, weight: 400, style: "normal"); context _draw(src, face, extra, fn) }
// 한/글 스크립트를 그대로 짠다. 숨: true면 수능 출제자처럼 작은 칸을 넣는다
#let math_hwp(src, face: font_stack, extra: 0, size: 1em, air: false) = _layout(src, face, extra, size, if air { _wasm.math_air } else { _wasm.math })
// LaTeX 수식: #라텍("\\frac{a}{b}") 또는 #라텍(`\frac{a}{b}`)
#let math_tex(src, face: font_stack, extra: 0, size: 1em) = _layout(if type(src) == str { src } else { src.text }, face, extra, size, _wasm.tex)

// ── 글자꼴: 한/글 엔진과 Typst 조판에서 모두 통한다 ──
#let _alpha = (
  bb: (0x1d538, ("C": "ℂ", "H": "ℍ", "N": "ℕ", "P": "ℙ", "Q": "ℚ", "R": "ℝ", "Z": "ℤ"), 0x1d7d8),
  cal: (0x1d49c, ("B": "ℬ", "E": "ℰ", "F": "ℱ", "H": "ℋ", "I": "ℐ", "L": "ℒ", "M": "ℳ", "R": "ℛ", "e": "ℯ", "g": "ℊ", "o": "ℴ"), none),
  frak: (0x1d504, ("C": "ℭ", "H": "ℌ", "I": "ℑ", "R": "ℜ", "Z": "ℨ"), none),
  sans: (0x1d5a0, (:), 0x1d7e2), mono: (0x1d670, (:), 0x1d7f6))
#let _style_str(s, style) = {
  let (base, except, digit) = _alpha.at(style)
  s.clusters().map(c => {
    let u = str.to-unicode(c.codepoints().at(0))
    if c in except { except.at(c) } else if u >= 65 and u <= 90 { str.from-unicode(base + u - 65) } else if u >= 97 and u <= 122 { str.from-unicode(base + 26 + u - 97) } else if digit != none and u >= 48 and u <= 57 { str.from-unicode(digit + u - 48) } else { c }
  }).join()
}
#let _style(c, style) = {
  if type(c) == str { return _style_str(c, style) }
  if c.has("children") { return c.children.map(x => _style(x, style)).join() }
  if c.has("text") and type(c.text) == str { return _style_str(c.text, style).clusters().map(symbol).join() }
  c
}
#let bb(c) = _style(c, "bb"); #let cal(c) = _style(c, "cal"); #let scr(c) = _style(c, "cal")
#let frak(c) = _style(c, "frak"); #let sans(c) = _style(c, "sans"); #let mono(c) = _style(c, "mono")
#let _mark(name, c) = { metadata(("hwpeq", name)); c }
#let bold(c) = _mark("bold", math.bold(c))
#let upright(c) = _mark("rm", math.upright(c))
#let italic(c) = _mark("it", math.italic(c))
#let dif = math.dif

// ── Typst 수식 → 한/글 스크립트. 옮길 수 없으면 none ──
#let _seq = [a *b*].func()
#let _sym = $a$.body.func()
#let _align = $&$.body.func()
#let _accents = ("→": "vec", "\u{20d7}": "vec", "↔": "dyad", "\u{0302}": "hat", "^": "hat", "\u{0303}": "tilde", "~": "tilde", "\u{0304}": "bar", "¯": "bar", "‾": "bar", "\u{0305}": "bar", "\u{0307}": "dot", "\u{0308}": "ddot", "\u{0301}": "acute", "\u{0300}": "grave", "\u{030c}": "check", "\u{0306}": "breve", "\u{030a}": "mathring", "←": "lvec", "\u{20d6}": "lvec", "\u{20e1}": "dyad", "\u{2212}": "bar", "–": "bar", "―": "bar", "⏜": "arch", "ˆ": "hat", "˜": "tilde", "˙": "dot", "·": "dot", "⋅": "dot", "¨": "ddot", "´": "acute", "`": "grave", "ˇ": "check", "˘": "breve", "∘": "mathring", "○": "mathring", "→\u{fe0e}": "vec")
#let _re_tall = regex("over|\^|_|sqrt|root|matrix|cases|sum|prod|int |atop|∑|∏|∫")
#let _delims = ("(": ("(", "("), ")": (")", ")"), "[": ("[", "["), "]": ("]", "]"), "{": ("{", "lbrace"), "}": ("}", "rbrace"), "|": ("|", "|"), "‖": ("||", "||"), "∥": ("||", "||"), "⟦": ("⟦", "⟦"), "⟧": ("⟧", "⟧"), "⟮": ("⟮", "⟮"), "⟯": ("⟯", "⟯"), "↑": ("↑", "↑"), "↓": ("↓", "↓"), "⌊": ("lfloor", "lfloor"), "⌋": ("rfloor", "rfloor"), "⌈": ("lceil", "lceil"), "⌉": ("rceil", "rceil"), "⟨": ("<", "langle"), "⟩": (">", "rangle"))
#let _char(s) = if s in ("{", "}") { if s == "{" { "lbrace" } else { "rbrace" } } else if s in _delims { _delims.at(s).at(1) } else if s == "#" { "\"#\"" } else { s }
#let _word(s) = "{rm \"" + s.replace("\"", "") + "\" it}"
#let _funcs = ("arcsin", "arccos", "arctan", "sinh", "cosh", "tanh", "coth", "sin", "cos", "tan", "cot", "sec", "csc", "log", "ln", "lg", "exp", "det", "dim", "gcd", "lcm", "max", "min", "mod", "arg", "ker", "hom")
#let _join(parts, conv) = {
  let out = parts.map(conv); if none in out { none } else { out.join(" ", default: "") }
}
#let to_hwp(c) = {
  let wrap(x) = { let r = to_hwp(x); if r == none { none } else { "{" + r + "}" } }
  if c == none { return "" }
  if type(c) == str { return c }
  let f = c.func(); let fields = c.fields()
  if f == math.equation { return to_hwp(c.body) }
  if f == _seq { 
    let parts = c.children.filter(x => x.func() != [ ].func())
    if parts.len() > 0 and parts.at(0).func() == metadata and type(parts.at(0).value) == array and parts.at(0).value.at(0, default: "") == "hwpeq" {
      let body_s = _join(parts.slice(1), to_hwp)
      return if body_s == none { none } else if parts.at(0).value.at(1) == "it" { "{it " + body_s + "}" } else { "{" + parts.at(0).value.at(1) + " " + body_s + " it}" }
    }
    return _join(parts, to_hwp) }
  if f == _sym { return _char(c.text) }
  if f == text {
    if c.text.match(regex("^[0-9.]+$")) != none { return c.text.clusters().join(" ") }
    if c.text.clusters().len() == 1 and c.text.match(regex("[a-zA-Z]")) == none { return _char(c.text) }
    return _word(c.text)
  }
  if f == [ ].func() { return "" }
  if f == _align { return "&" }
  if f == linebreak { return "#" }
  if f == math.frac { let (a, b) = (wrap(c.num), wrap(c.denom)); return if none in (a, b) { none } else { "{" + a + " over " + b + "}" } }
  if f == math.binom { let (a, b) = (wrap(c.upper), wrap(c.lower.join($,$.body))); return if none in (a, b) { none } else { "binom" + a + b } }
  if f == math.root {
    let a = wrap(c.radicand); let i = c.at("index", default: none)
    if i == none { return if a == none { none } else { "sqrt " + a } }
    let k = wrap(i); return if none in (a, k) { none } else { "root " + k + " of " + a }
  }
  if f == math.op {
    let s = if type(c.text) == str { c.text } else if c.text.has("text") { c.text.text } else { "" }
    return if s == "lim" { "lim" } else if s in ("lim sup", "limsup") { "limsup" } else if s in ("lim inf", "liminf") { "liminf" } else if s in _funcs and not c.at("limits", default: false) { " " + s + " " }
      else if s != "" and c.at("limits", default: false) { " UNDEROVER {rm \"" + s + "\" it} " } else if s != "" { _word(s) } else { none }
  }
  if f in (math.limits, math.scripts, math.mid) { return to_hwp(c.body) }
  if f == math.primes { return "'" * c.count }
  if f == math.attach {
    let core = c.base; let stretched = core.func() == math.stretch; if stretched { core = core.body }
    let outer = core; if core.func() == math.limits { core = core.body }
    let is_arrow = core.func() == _sym and core.text.match(regex("^[←→↔⇐⇒⇔↦↪↩⇌⇋⟵⟶⟷⟸⟹⟺]$")) != none
    if (is_arrow or stretched) and core.func() == _sym and (fields.at("t", default: none) != none or fields.at("b", default: none) != none) {
      let (a, b) = (wrap(fields.at("t", default: none)), wrap(fields.at("b", default: none)))
      return if none in (a, b) { none } else { " XARROW " + (("⟵": "←", "⟶": "→", "⟷": "↔", "⟸": "⇐", "⟹": "⇒", "⟺": "⇔").at(core.text, default: core.text)) + " " + a + " " + b + " " }
    }
    if outer.func() == math.limits and not (core.func() == math.op or (core.func() == _sym and core.text.match(regex("[∑∏∐⋃⋂⨁⨂⨀⋁⋀⨆]")) != none)) {
      let base = wrap(core); let (a, b) = (wrap(fields.at("t", default: none)), wrap(fields.at("b", default: none)))
      return if none in (base, a, b) { none } else { " UNDEROVER " + base + (if b == "{}" { "" } else { " _" + b }) + (if a == "{}" { "" } else { " ^" + a }) + " " }
    }
        let base = to_hwp(c.base); if base == none { return none }
    let is_single = c.base.func() in (_sym, math.op, math.limits, math.lr) or (c.base.func() == text and c.base.text.len() == 1)
    if not is_single { base = "{" + base + "}" }
    let pre = ""; let post = ""
    if "tl" in fields or "bl" in fields { pre = "{}"; for (k, s) in (("bl", "_"), ("tl", "^")) { if k in fields { let r = wrap(fields.at(k)); if r == none { return none }; pre += s + r } } }
    let sup = fields.at("t", default: fields.at("tr", default: none)); let sub = fields.at("b", default: fields.at("br", default: none))
    let sup_r = if "t" in fields { fields.at("tr", default: none) } else { none }; let sub_r = if "b" in fields { fields.at("br", default: none) } else { none }
    if sup_r != none { if sup_r.func() == math.primes { base += "'" * sup_r.count } else { sup = sup + sup_r } }
    if sub_r != none { sub = sub + sub_r }
    if sup != none and sup.func() == math.primes { base += "'" * sup.count; sup = none }
    else if sup != none and sup.func() == _seq and sup.children.len() > 0 and sup.children.at(0).func() == math.primes { base += "'" * sup.children.at(0).count; sup = sup.children.slice(1).join() }
    if sub != none { let r = wrap(sub); if r == none { return none }; post += " _" + r }
    if sup != none { let r = wrap(sup); if r == none { return none }; post += " ^" + r }
    return pre + base + post + " "
  }
  if f == math.lr {
    let b = c.body; let cells = if b.func() == _seq { b.children.filter(x => x.func() != [ ].func()) } else { (b,) }
    if cells.len() < 2 { return to_hwp(b) }
    let src(x) = if x.has("text") and type(x.text) == str { x.text } else { "" }
    let (o, z) = (src(cells.first()), src(cells.last()))
    let mid_s = _join(cells.slice(1, -1), to_hwp); if mid_s == none { return none }
    if o in _delims and z in _delims {
      return if mid_s.contains(_re_tall) or o in ("|", "‖") { " LEFT " + _delims.at(o).at(0) + " " + mid_s + " RIGHT " + _delims.at(z).at(0) + " " } else { _delims.at(o).at(1) + " " + mid_s + " " + _delims.at(z).at(1) }
    }
    let all_s = to_hwp(b); if all_s == none { return none }
    if o in _delims and o in ("(", "[", "{", "|", "‖", "⟨", "⌊", "⌈") { return " LEFT " + _delims.at(o).at(0) + " " + _join(cells.slice(1), to_hwp) + " RIGHT . " }
    if z in _delims { return " LEFT . " + _join(cells.slice(0, -1), to_hwp) + " RIGHT " + _delims.at(z).at(0) + " " }
    return all_s
  }
  if f in (math.mat, math.vec, math.cases) {
    let rows = if f == math.mat { c.rows.map(r => r.map(to_hwp)) } else { c.children.map(x => (to_hwp(x),)) }
    if rows.flatten().contains(none) { return none }
    let body_s = rows.map(r => r.join(" & ")).join(" # ")
    if f == math.cases { return if c.at("reverse", default: false) { " LEFT . lpile {" + body_s + "} RIGHT } " } else { "cases {" + body_s + "}" } }
    let delim = c.at("delim", default: ("(", ")")); if type(delim) != array { delim = (delim, delim) }
    let name(g) = if g == none { "." } else { _delims.at(g, default: (".",)).at(0) }
    let aug = c.at("augment", default: none); let n = if type(aug) == int { aug } else if type(aug) == dictionary and type(aug.at("vline", default: none)) == int { aug.vline } else { 0 }
    if n < 0 and rows.len() > 0 { n += rows.at(0).len() }
    let pre = if n > 0 and n < 10 { " augment " + str(n) } else { "" }
    let algn = c.at("align", default: center); let env = if algn == left { " lmatrix {" } else if algn == right { " rmatrix {" } else { " matrix {" }
    return " LEFT " + name(delim.at(0)) + pre + env + body_s + "} RIGHT " + name(delim.at(1)) + " "
  }
  if f == math.accent { let a = wrap(c.base); let acc = if type(c.accent) == str { c.accent } else { to_hwp(c.accent) }; if a != none and acc in ("\u{20db}", "\u{20dc}") { return "ddot {dot " + a + "}" }; let n = _accents.at(acc, default: none); return if none in (a, n) { none } else { n + " " + a } }
  if f in (math.overline, math.underline) { let a = wrap(c.body); return if a == none { none } else { (if f == math.overline { "bar " } else { "underline " }) + a } }
  if f in (math.overbrace, math.underbrace) {
    let a = wrap(c.body); let n = wrap(c.at("annotation", default: none))
    return if none in (a, n) { none } else if f == math.overbrace { "overbrace " + a + " " + n } else { "underbrace " + n + " " + a }
  }
  if f == h {
    let a = c.amount
    return if a == 1.0001em { "&" } else if type(a) == fraction { none } else if type(a) != length { "`" } else {
      let e = a.em + a.abs.pt() / 10
      if e <= 0.02 { "" } else if e < 0.4 { "`" * calc.max(1, int(calc.round(e / 0.15))) } else { "~" * calc.max(1, int(calc.round(e / 0.5))) }
    }
  }
  if f == metadata or f == v { return "" }
  if f == math.cancel { let a = wrap(c.body); return if a == none { none } else { (if c.at("cross", default: false) { "xcancel " } else if c.at("inverted", default: false) { "bcancel " } else { "cancel " }) + a } }
  if f in (math.underbracket, math.overbracket) { let a = wrap(c.body); let n = wrap(c.at("annotation", default: none)); return if none in (a, n) { none } else { (if f == math.overbracket { "overbracket " + a + " ^" } else { "underbracket " + a + " _" }) + n } }
  if f in (math.overparen, math.overshell) { let a = wrap(c.body); let n = wrap(c.at("annotation", default: none)); return if none in (a, n) { none } else if n == "{}" { "arch " + a } else { "UNDEROVER {arch " + a + "} ^" + n } }
  if f in (math.underparen, math.undershell) { let a = wrap(c.body); let n = wrap(c.at("annotation", default: none)); return if none in (a, n) { none } else if n == "{}" { "uarch " + a } else { "UNDEROVER {uarch " + a + "} _" + n } }
  if f == math.stretch { return to_hwp(c.body) }
  if f == box or f == block { return if c.at("body", default: none) == none { "" } else { to_hwp(c.body) } }
  if f == hide { let a = wrap(c.body); return if a == none { none } else { "phantom " + a } }
  if f == math.class { return to_hwp(c.body) }
  if f == strong { let a = to_hwp(c.body); return if a == none { none } else { "{bold " + a + " it}" } }
  if "child" in fields { return to_hwp(c.child) }
  none
}
#let to_script(it) = {
  let s = to_hwp(it.body)
  if s == none { none } else if it.body.func() == _seq and it.body.children.any(x => x.func() == linebreak) { "eqalign {" + s + "}" } else if it.body.func() == _seq and it.body.children.any(x => x.func() == _align) { s.replace("&", "") } else { s }
}
#let show_hwpeq(body, face: font_stack, extra: 0, size: 1em) = {
  show math.equation: it => {
    let s = to_script(it)
    if s == none { it }
    else if it.block { block(width: 100%, align(center, math_hwp(s, face: face, extra: extra, size: size, air: true))) }
    else { math_hwp(s, face: face, extra: extra, size: size, air: true) }
  }
  body
}
