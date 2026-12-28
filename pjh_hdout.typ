// PJH 유인물 v4.4 - pjh.typ의 자식
//   #import "/pjh_hdout.typ": *
//   #show: page_hdout.with(subject: "대수", unit: "1. 지수함수와 로그함수")
//
// 여기에는 유인물에서만 쓰는 이름을 둔다. 다른 문서를 만들 때는 이 파일을 복사해 이름을 바꾼다

#import "pjh.typ": *

#let page_hdout = page_base.with(paper: "A4", digits: "math")

// ── 박스 ── solid: 교과서의 내용
#let comp_cncpt = comp_box.with("교과서 개념")
#let comp_indir = comp_box.with("교과서 간접")
#let comp_prop = comp_box.with("성질")
#let comp_goal = comp_box.with("학습 목표")
// gray: 찾아보는 것
#let comp_deriv = comp_box.with("유도", kind: "gray")
#let comp_data = comp_box.with("자료", kind: "gray", num: true)
#let comp_src(name, orig, note) = comp_data(name, block(width: 100%, inset: (y: 3mm), stack(spacing: 3mm, text_orig(orig), note)))
#let comp_ans(start: 1, ..ans) = comp_box("정답", kind: "gray", grid(columns: (20mm,) * 5, column-gutter: 5mm,
  ..ans.pos().enumerate().map(((i, x)) => box(height: 9mm, align(horizon, { box(width: 8mm, text_num(text_small[#(start + i)])); x })))))
// line: 문제를 푸는 것
#let comp_skill = comp_box.with("실전 개념", kind: "line")
#let comp_idea = comp_box.with("실전 발상", kind: "line")

// ── 박스가 아닌 것 ──
#let comp_exmpl = comp_solv.with("예제")
#let comp_tip = comp_note.with("Tip")
#let text_exam = text_mark("실전")

// ── 첫 장과 확인문제 ──
#import "src/tokens.typ": st_conf, len_unit, thk_box, clr_sub, clr_aux
#import "src/text.typ": make_block, make_row, make_wide, draw_sep, text_key, fmt_lead, get_parts, is_mark, fmt_oneline
// 첫 장의 목차. 소주제 이름과 쪽은 원고에서 읽고, 학습 목표만 순서대로 적는다
//   #tabl_goal[목표][목표]   확인문제의 소주제는 넣지 않는다
#let word_quiz = "확인문제"
#let tabl_goal(..goals) = make_block(slot: "wide", context {
  let s = st_conf.get()
  let wid = (75mm, len_unit, 1fr, len_unit, 10mm)
  let chk = box(width: 3.6mm, height: 3.6mm, baseline: 0.4mm, stroke: thk_box + clr_aux)
  let name(h) = fmt_oneline(get_parts(h.body).filter(x => not is_mark(x)).join())
  let heads = query(selector(heading).after(here())).filter(h => h.level <= 2)
  let stop = heads.position(h => h.level == 1 and h.body == [#word_quiz])
  if stop != none { heads = heads.slice(0, stop) }
  let a = goals.pos()
  let n = heads.filter(h => h.level == 2).len()
  // 첫 조판에서는 제목을 아직 찾지 못해 0개로 나온다
  if n > 0 and n != a.len() { panic("학습 목표는 " + str(a.len()) + "개, 소주제는 " + str(n) + "개입니다") }
  let i = 0
  make_wide({
    make_row(9mm, wid, text_small[소주제], [], text_small[학습 목표], [], text_small[확인])
    for x in heads {
      draw_sep
      if x.level == 1 { make_row(9mm, (1fr, auto), text(weight: 700, fill: s.ink, name(x)), text_small[#counter(page).at(x.location()).first()쪽]) }
      else {
        let mark = get_parts(x.body).find(is_mark)
        make_row(9mm, wid, { h(len_unit); name(x); if mark != none { h(2mm); text(size: 8pt, fill: s.ink, mark.value.mark) } }, [], a.at(i), [], { chk; h(2.8mm); chk }); i += 1
      }
    }
    draw_sep
  })
})
// 확인문제의 답. 문제 바로 아래에 쓴다: + 문제 #text_ans[답]
#let text_ans(body) = { linebreak(); fmt_lead(text_key[답], body) }
