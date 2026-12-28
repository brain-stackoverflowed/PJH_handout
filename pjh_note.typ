// PJH 강의 요약 v4.2 - pjh.typ의 자식
//   #import "/pjh_note.typ": *
//   #show: page_note.with(subject: "선형대수", unit: "5장 고윳값")
//
// 대학 강의 요약, 스터디 노트용 이름. 유인물(pjh_hdout.typ)과 모양은 같고 머리 이름만 다르다

#import "pjh.typ": *

#let page_note = page_base.with(paper: "A4")

// solid: 외울 것
#let comp_def = comp_box.with("정의", num: true)
#let comp_thm = comp_box.with("정리", num: true)
#let comp_cor = comp_box.with("따름정리", num: true)
// gray: 찾아볼 것
#let comp_prf = comp_box.with("증명", kind: "gray")
#let comp_ex = comp_box.with("예", kind: "gray", num: true)
#let comp_data = comp_box.with("자료", kind: "gray", num: true)
// line: 해 볼 것
#let comp_exer = comp_solv.with("연습", sol_head: "풀이")

#let comp_warn = comp_note.with("주의")
