// PJH 유인물 v4.2 - pjh.typ의 자식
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
