#import "../pjh_hdout.typ": *
#import "../src/guide.typ": *
#import "../pjh_hdout.typ" as pjh
#import "../src/layout.typ": build
#import "../src/text.typ": make_block, draw_sep, make_row
#show raw: set text(font: ("DejaVu Sans Mono", "Pretendard"), size: 7.5pt)
#let pkg = sys.inputs.at("root", default: "/")
#show: page_hdout.with(subject: "PJH Typst Guide", unit: "v4.2", logo: "PJH")
#let gd_math(..a) = make_block(slot: "wide", pad(left: -50mm, {
  draw_sep
  for it in a.pos() { make_row(9mm, (85mm, 1fr), it, pad(top: 1mm, bottom: 1.8mm, eval(it.text, mode: "markup", scope: dictionary(pjh)))); draw_sep }
}))
// 소주제까지 든 견본. 쪽 꼬리에는 나오지 않는다
#let sheet(body) = { set heading(outlined: false); build(body) }

#page_cover("T", [PJH Typst 가이드], [처음 쓰는 사람을 위한 설명서])

= 처음 10분

#gd_title("1", "준비", "한 번만")

#gd_rows((8mm, 1fr),
  [①], [#link("https://code.visualstudio.com")[VS Code]를 설치한다. 왼쪽의 확장(네모 네 개)에서 *Tinymist Typst*를 찾아 설치한다.],
  [②], [GitHub에서 초록색 *Code* → *Download ZIP*을 눌러 받고 압축을 푼다.],
  [③], [VS Code에서 *파일 → 폴더 열기*로 그 폴더를 연다. 파일 하나가 아니라 폴더여야 한다.],
)

#gd_title("2", "고치고 저장하기", "start.typ")

#make_block(slot: "wide", pad(left: -50mm, grid(columns: (76mm, 88mm), column-gutter: 6mm,
  block(fill: gd_bg, inset: 3mm, width: 100%, gd_code(raw(lang: "typ", block: true, read("../start.typ").split("\n").slice(1, 26).join("\n").replace("../pjh_hdout.typ", pkg.slice(1) + "../pjh_hdout.typ")))),
  block(fill: gd_bg, inset: 3mm, width: 100%, image("../src/guide_start.png", width: 100%)),
)))

#gd_rows((8mm, 1fr),
  [①], [`start.typ`을 열고 글을 바꾼 뒤 저장(Ctrl+S)한다. 같은 폴더에 `start.pdf`가 생긴다.],
  [②], [오른쪽 위의 돋보기 아이콘을 누르면 미리보기가 옆에 열린다.],
  [③], [새 유인물은 `start.typ`을 복사해 시작한다. 완성된 원고는 `examples` 폴더에 있다.],
)

#page_break

= 무엇을 쓸까

위에서부터 묻고 처음 "예"가 나온 것을 쓴다. 모두 아니면 본문으로 쓴다.

#gd_rows((70mm, 45mm, 1fr),
  [문제를 풀이까지 보여 주는가], `comp_exmpl`, [예제와 해설],
  [원문이나 자료를 읽는가], [`comp_src` `comp_data`], [사료, 자료],
  [결론을 얻는 과정이 필요한가], `comp_deriv`, [유도. 단계와 근거],
  [답에 따라 갈라지는가], `diag_tree`, [갈라지는 트리],
  [무엇 안에 무엇이 속하는가], `diag_nest`, [속하는 트리],
  [둘 이상을 같은 기준으로 견주는가], `tabl_cmpr`, [견주는 표],
  [순서가 있고 단계마다 설명도 있는가], `diag_flow`, [흐름],
  [순서나 같은 뜻뿐인가], `diag_rel`, [관계],
  [다시 찾아볼 결론인가], `comp_box`, [박스. 머리 이름은 마음대로],
  [나란한 사실이 여럿인가], [`-` 또는 `+`], [목록],
)

#gd_title("소주제", "하나에 핵심 하나", "")

#gd_rows((30mm, 1fr),
  [*여는 글*], [무엇을 왜 보는지 한두 문장],
  [*핵심*], [위에서 고른 것 하나. 둘이면 소주제를 나눈다],
  [*닫는 글*], [쓰임이나 예. 없어도 된다],
)

#page_break

= 한눈에 보기

#gd_gallery(
  gd_mini("comp_box", "박스", comp_box("정리")[근과 계수의 관계][$a != 0$][
    + $alpha + beta = -b/a$
    + $alpha beta = c/a$
  ]),
  gd_mini("comp_exmpl", "예제와 해설", comp_exmpl[0000학년도 \ 모의평가 00번][$2^(1/2) times 8^(1/2)$의 값은?][
    / $8^(1/2) = 2^(3/2)$: 밑을 2로 통일
  ]),
  gd_mini("diag_flow", "흐름", wide: false, diag_flow[
    / 문장: 의미와 역할을 찾는다.
    / 덩잇글: 문장 사이의 관계를 본다.
    / 문단: 서술 방식을 잡는다.
  ]),
  gd_mini("diag_rel", "관계", wide: false, diag_rel[거듭제곱근][지수의 확장][지수함수]),
  gd_mini("diag_tree", "갈라지는 트리", wide: false, diag_tree[
    - $n$의 홀짝
      - 짝수
        - $a > 0$이면 2개
        - $a < 0$이면 없음
      - 홀수
        - 항상 1개
  ]),
  gd_mini("diag_nest", "속하는 트리", wide: false, diag_nest[
    - 실수
      - 유리수
        - 정수
        - 정수가 아닌 유리수
      - 무리수
  ]),
  gd_mini("tabl_cmpr", "견주는 표", wide: false, tabl_cmpr(4)[구분][백제][고구려][신라][전성기 왕][근초고왕][광개토 대왕][진흥왕][제도][22담로][태학][화랑도]),
  gd_mini("tabl_clue", "단서 표", tabl_clue[밑이 다른 거듭제곱][가장 작은 밑으로 통일][$8^x = 2^(3x)$][거듭제곱근이 섞인 식][유리수인 지수로 고침][$root(3, a^2) = a^(2/3)$]),
  gd_mini("diag_plot", "그래프", wide: false, zoom: 0.4, page_split(
    diag_plot(x => calc.pow(x, 4), x: (-1.62, 1.62), label: $y = x^4$, hlines: ((6, [$y = 6$]),), drops: ((1.565, $root(4, 6)$),)),
    diag_plot(x => calc.pow(x, 5), x: (-1.475, 1.475), label: $y = x^5$, hlines: ((6, [$y = 6$]),), drops: ((1.431, $root(5, 6)$),)))),
  gd_mini("comp_tip", "Tip", comp_tip[높은 확률로 이 중 한두 가지는 출제된다.]),
  gd_mini("comp_src", "사료", comp_src[광개토 대왕릉비][왕이 보병과 기병 5만을 보내어 신라를 구원하게 하였다.][
    + 왕은 신라에 침입한 왜를 물리쳤다.
  ]),
  gd_mini("comp_prob, comp_ans", "확인문제와 정답", { comp_prob(start: 10)[+ (고구려 / 백제 / 신라)는 사비로 천도하였다.]; comp_ans(start: 10)[백제][신라][발해] }),
)

#page_break

= 시작하기

#gd_title("원고", "첫 두 줄", "VS Code에서 폴더를 연 상태에서")

#gd_rows((20mm, 1fr),
  [*입력*], raw(lang: "typ", block: true, "#import \"" + pkg + "pjh_hdout.typ\": *\n#show: page_hdout.with(subject: \"대수\", unit: \"1. 지수함수와 로그함수\")"),
)

#gd_title("쪽", "A4의 자리", "모든 수는 mm")

#make_block(slot: "wide", pad(left: -50mm, gd_page("guide_page.png",
  ("m", "a", 185, 20, "쪽 머리. subject, unit"),
  ("m", "b", 62, 47, "단원 제목  = [1]"),
  ("m", "c", 58, 104, "소주제  == 1-1"),
  ("m", "d", 190, 115, "박스는 5 안쪽에서 시작"),
  ("m", "e", 190, 170, "본문"),
  ("m", "f", 190, 275, "쪽 꼬리. 저절로"),
  ("h", 287, 0, 20, "20"), ("h", 287, 20, 65, "45"), ("h", 287, 70, 190, "본문 120"),
  ("v", -12, 0, 24, "24"), ("v", -12, 24, 33, "9"),
)))

#gd_rows((22mm, 48mm, 1fr),
  `subject` + [, ] + `unit`, [`"대수"`, `"1. 지수함수"`], [머리말의 과목과 단원],
  `paper`, [`"A4"` `"B5"` `"A5"`], [판형. 기본은 A4],
  `digits`, [`"math"` `"body"`], [본문 속 숫자의 서체. 국어, 사회는 `"body"`],
  `mathfont`, [`"open"` 등], [수식 서체(`src/fonts.typ`). 간격은 `mathgap`: `"평가원"` 등],
  `head`, [`"위"`], [소소주제 제목을 본문 위의 한 줄로. 기본은 본문의 왼쪽인 `"옆"`],
  `logo`, [`"우리반"`, `none`], [쪽 머리 오른쪽의 이름. 늘 쓰는 것은 `src/config.typ`에 적음],
  `lang`, [`"ko"` `"en"`], [조건, 해설처럼 저절로 들어가는 말의 언어],
  `accent` + [, ] + `ink`, [`rgb("#8A55B0")`], [포인트 색과 포인트 글자 색],
)

#page_break

#gd_title("파일", "부모와 자식", "원고는 자식을 부른다")

#gd_rows((42mm, 1fr),
  `pjh.typ`, [부모. 모든 문서가 함께 쓰는 모양. 머리 이름은 없음],
  `pjh_hdout.typ`, [자식. 학습 유인물의 머리 이름. 원고는 `page_hdout`으로 시작],
  `pjh_note.typ`, [자식. 강의 요약의 머리 이름(정의, 정리, 증명, 예). 원고는 `page_note`로 시작],
  `src/config.typ`, [*내 설정.* 로고, 포인트 색, 수식 서체. 처음에 여기만 바꾸면 됨],
  `src/tokens.typ`, [색(`clr_`), 간격(`len_`), 선 굵기(`thk_`)],
  `src/fonts.typ`, [본문과 수식의 서체],
)

#gd_title("새 문서 종류", "자식 하나 더 만들기", "예: 회의 자료")

#gd_rows((20mm, 1fr),
  [*입력*], ```typ
// pjh_meet.typ
#import "pjh.typ": *
#let page_meet = page_base.with(paper: "A4")
#let comp_todo = comp_box.with("할 일", kind: "line", num: true)
#let comp_dcsn = comp_box.with("결정")
```,
)

#gd_title("이름", "종류_줄임말", "앞부분만 치면 VS Code가 목록을 보여 준다")

#gd_rows((20mm, 62mm, 20mm, 1fr),
  `page_`, [쪽. 유인물, 표지, 쪽 나눔, 두 단], `comp_`, [박스와 문제],
  `diag_`, [관계, 흐름, 트리, 그래프], `tabl_`, [표],
  `text_`, [작은 글, 딱지], `math_`, [LaTeX, 한/글 수식],
)

#page_break

#let ex_text = sheet[
  == 1-1 거듭제곱과 \ 지수법칙 #text_exam
  $a$를 $n$번 곱한 수에서 $a$를 *밑*이라 한다. _조건을 먼저 확인한다._ #text_small[보조 설명]
  + 8의 세제곱근은 3개이다.
  + 81의 네제곱근은 4개이다.
]
#gd_card("글", "제목, 본문, 항목", "소주제 하나에 핵심 하나", ```
== 1-1 거듭제곱과 \ 지수법칙 #text_exam
$a$를 $n$번 곱한 수에서 $a$를 *밑*이라 한다. _조건을 먼저 확인한다._ #text_small[보조 설명]
+ 8의 세제곱근은 3개이다.
+ 81의 네제곱근은 4개이다.
```, gd_panel(ex_text, dims: h => (
  ("m", "a", 0, 3), ("m", "b", 0, 9),
  ("v", 173, 0, 6, "6"), ("v", 173, 6, 9, "3"), ("v", 173, 9, 15, "6"),
  ("h", auto, 0, 45, "45"), ("h", auto, 45, 50, "5"), ("h", auto, 50, 170, "본문 120"),
)), gd_spec(
  [a 번호], [`1-1`은 저절로 포인트 색. 뒤의 딱지는 `#text_exam`], [b 이름], [` \ `에서 줄바꿈. `=`은 단원, `==`은 소주제],
  [굵게], [`*새 용어*`], [밑줄], [`_기억할 문장_`. 한 쪽에 두 곳까지],
  [항목], [순서가 있으면 `+`, 없으면 `-`], [새 문단], [빈 줄],
  [소주제 번호], [`1-1` `1.1` `1.` `제1절` `1강`을 알아봄], [작은 제목], [`===` 본문 자리에 굵게],
))



#let ex_gap = sheet[
  == 1-1 소주제
  여는 글
  #comp_box("성질")[이름][본문]
  닫는 글
  == 1-2 다음 소주제
  여는 글
]
#gd_card("간격", "세 단계", "저절로 들어간다. 원고에 적지 않는다", ```typ
#let len_in = 3mm      // 안: 글과 항목 사이, 박스 속
#let len_gap = 6mm     // 묶음: 글과 컴포넌트 사이
#let len_sect = 12mm   // 주제: 소주제 앞
```, gd_panel(ex_gap, dims: h => {
  let b = gd_hgt(comp_box("성질")[이름][본문]) / 1mm
  let t = 12
  (("v", 173, t, t + 6, "6"), ("v", 173, t + 6 + b, t + 12 + b, "6"), ("v", 173, t + 18 + b, t + 30 + b, "12"), ("v", 48, t + 6, t + 9, "3"))
}), gd_spec([눈금], [가로는 5mm, 세로 줄은 6mm], [바꾸는 곳], [`src/tokens.typ`]))

#page_break

#let ex_line = comp_deriv[거듭제곱근의 곱][$a>0, space b>0$][
  / $(root(n,a) root(n,b))^n = a b$: 지수법칙
  / $root(n,a) root(n,b) > 0$: 양수끼리의 곱
  / $root(n,a) root(n,b) = root(n, a b)$: 양의 $n$제곱근은 하나
]
#gd_card("선", "가로선과 세로선", "굵기가 뜻을 나눈다", ```typ
#comp_deriv[거듭제곱근의 곱][$a>0, space b>0$][
  / $(root(n,a) root(n,b))^n = a b$: 지수법칙
  / $root(n,a) root(n,b) > 0$: 양수끼리의 곱
  / $root(n,a) root(n,b) = root(n, a b)$: 양의 $n$제곱근은 하나
]
```, gd_panel(ex_line, dims: h => (
  ("m", "a", 5, 0), ("m", "b", 50, h * 2 / 3), ("m", "a", 5, h),
  ("v", 173, 0mm, h / 3, "12"),
  ("h", auto, 5, 50, "45"), ("h", auto, 50, 170, "b는 본문 폭 120"),
)), gd_spec(
  [a 박스 선], [0.18mm. 포인트 색이나 회색. 박스의 처음과 끝], [b 행 사이 선], [0.12mm 회색(\#9C9C9C). 행과 행 사이에만],
  [b를 긋는 곳], [단계(`/ 식: 근거`)와 표는 저절로. 다른 곳은 `#comp_line`], [b가 없는 곳], [항목(`+`)과 글. 번호가 이미 나누기 때문],
  [흐름 세로선], [0.3mm 회색. 글에서 2mm 왼쪽], [해설 세로선], [0.3mm 포인트 색. 글에서 5mm 왼쪽],
  [머리 선], [0.7mm 포인트 색. 쪽마다 하나], [금지], [표의 세로선, 장식선. 점선은 그래프에만],
))

#page_break

= 박스

#let ex_box = comp_box("정리")[근과 계수의 관계][$a != 0$][
  + $alpha + beta = -b/a$
  + $alpha beta = c/a$
]
#gd_card("comp_box", "박스", "다시 찾아볼 것. 결론과 자료", ```typ
#comp_box("정리")[근과 계수의 관계][$a != 0$][
  + $alpha + beta = -b/a$
  + $alpha beta = c/a$
]
```, gd_panel(ex_box, dims: h => (
  ("m", "a", 5, 3), ("m", "b", 5, 12), ("m", "c", 5, 21),
  ("v", 173, 0, 6, "6"), ("v", 173, 6, 9, "3"),
  ("h", auto, 0, 5, "5"), ("h", auto, 5, 25, "20"), ("h", auto, 50, 170, "본문 120"),
)), gd_spec(
  [a 머리], [첫 칸의 글. 길면 5mm씩 40mm까지], [b 이름], [굵게. 머리 아래 3mm],
  [c 조건], [8pt 회색. 빼도 됨. 앞말은 `cond_head`], [선], [위아래 0.18mm. 세로선은 없음],
  [번호], [`num: true`이면 같은 머리끼리 1, 2, 3], [쪽 나눔], [반 쪽보다 길면 다음 쪽으로 이어짐],
))

#gd_card("kind", "박스의 종류", "색이 아니라 쓰임으로 고름", ```typ
#comp_box("정리")[…]
#comp_box("실험", kind: "gray", num: true)[…]
#comp_box("전략", kind: "line")[…]
```, gd_panel({
  comp_box("정리")[solid][교과서의 내용. 기본값]
  comp_box("실험", kind: "gray", num: true)[gray][찾아보는 것. 자료, 유도, 정답]
  comp_box("전략", kind: "line")[line][문제를 푸는 것. 실전 개념, 예제]
}), gd_spec([내 박스], [`#let comp_thm = comp_box.with("정리")`], [두는 곳], [한 원고면 원고 위, 여러 원고면 `pjh_hdout.typ`]))


#page_break

#let ex_cline = comp_box("정리")[비문의 활용][
  비문에 나오는 세력과 연도를 먼저 표시한다.
  #comp_line
  + 신라 구원은 *400년*이다.
  + 그 뒤 금관가야가 약해진다.
  #comp_line
  같은 시기의 백제는 왜와 손을 잡았다.
]
#gd_card("comp_line", "내가 넣는 가로선", "박스 안에서 덩이를 나눌 때", ```typ
#comp_box("정리")[비문의 활용][
  비문에 나오는 세력과 연도를 먼저 표시한다.
  #comp_line
  + 신라 구원은 *400년*이다.
  + 그 뒤 금관가야가 약해진다.
  #comp_line
  같은 시기의 백제는 왜와 손을 잡았다.
]
```, gd_panel(ex_cline, dims: h => (("m", "a", 50, 30), ("v", 173, 9, 12, "3"), ("v", 173, 12, 15, "3"), ("h", auto, 50, 170, "본문 120"))), gd_spec(
  [a 선], [0.12mm 회색. 본문 폭. 위아래 간격은 저절로], [둘 수 있는 곳], [박스, 해설, 본문의 어디든],
  [번호], [항목과 단계의 번호는 선을 넘어 이어짐], [저절로 긋는 선], [`comp_box(…, sep: false)`이면 단계 사이에 긋지 않음],
))

#let ex_fill = { comp_box("정리")[비문의 활용][
  비문에 나오는 세력과 연도를 먼저 표시한다.
  #comp_fill[신라 구원은 *400년*이다.]
  같은 시기의 백제는 왜와 손을 잡았다.
]; tabl_cmpr(4, fill_row: 1)[구분][백제][고구려][신라][왕][근초고왕][광개토 대왕][진흥왕][제도][22담로][#comp_fill[태학]][화랑도] }
#gd_card("comp_fill", "회색 바탕", "여럿 가운데 하나를 짚을 때", ```typ
#comp_box("정리")[비문의 활용][
  비문에 나오는 세력과 연도를 먼저 표시한다.
  #comp_fill[신라 구원은 *400년*이다.]
  같은 시기의 백제는 왜와 손을 잡았다.
]
#tabl_cmpr(4, fill_row: 1)[구분][백제][고구려][신라]…[22담로][#comp_fill[태학]][화랑도]
```, gd_panel(ex_fill, dims: h => (("m", "a", 47.5, 16.5), ("h", auto, 47.5, 50, "2.5"), ("h", auto, 50, 170, "본문 120"))), gd_spec(
  [a 바탕], [`#F1F2F2`. 글의 시작선은 그대로], [감쌀 수 있는 것], [글, 단계, 박스, 표의 칸, 관계의 칸],
  [표의 줄과 열], [`fill_row: 1` `fill_col: (2, 3)` 1부터 셈], [박스 전체], [`comp_box(…, fill: true)`],
  [선], [바탕이 이미 나누므로 위아래에 긋지 않음], [양], [한 박스나 표에 한 곳. 많으면 짚는 뜻이 없어짐],
))



#let ex_std = sheet[
  === 작은 제목
  - 순서가 없는 목록
    - 두 칸 들여쓰면 한 단계 안으로
  #figure(table(columns: (30mm, 1fr, 1fr), [방법], [구하는 것], [비용], [반복법], [하나], [작다], [분해법], [모두], [크다]), caption: [두 방법의 비교])
]
#gd_card("Typst 기본", "표, 그림, 코드, 각주", "Typst 문법이 그대로 됨", ```
=== 작은 제목
- 순서가 없는 목록
  - 두 칸 들여쓰면 한 단계 안으로
#figure(table(columns: (30mm, 1fr, 1fr), [방법], [구하는 것], [비용], …), caption: [두 방법의 비교])
```, gd_panel(ex_std), gd_spec(
  [그림], [`#figure(image("파일.png"), caption: [설명])`], [코드], [역따옴표 세 개로 감쌈],
  [각주], [`글#footnote[각주]`], [인용], [`#quote(block: true)[원문]` 바탕체로],
  [링크], [`#link("https://…")[글]`], [식 번호], [`#set math.equation(numbering: "(1)")`],
))

#page_break

#gd_card("만들어 둔 박스", "유인물의 머리 이름", "pjh_hdout.typ에 있다. 쓰는 법은 모두 같다", ```typ
#comp_cncpt[이름][조건][본문]
```, gd_panel({
  counter("box-자료").update(0)
  comp_cncpt[comp_cncpt][교과서에 그대로 나오는 개념]
  comp_indir[comp_indir][교과서에 흩어져 있는 내용]
  comp_prop[comp_prop][개념에서 따라 나오는 결론]
  comp_deriv[comp_deriv][결론을 얻는 과정. 본문은 단계(`/ 식: 근거`)로 쓴다]
  comp_data[comp_data][읽을 자료. 번호는 저절로 붙는다]
  comp_skill[comp_skill][문제를 푸는 도구]
  comp_idea[comp_idea][문제를 보는 방법]
}), gd_spec([학습 목표], [`#comp_goal[+ ~할 수 있다.]` 본문만 받음], [강의 요약], [`pjh_note.typ`에는 `comp_def` `comp_thm` `comp_cor` `comp_prf` `comp_ex` `comp_exer` `comp_warn`]))

#page_break

#let ex_src = comp_src[광개토 대왕릉비][왕이 보병과 기병 5만을 보내어 신라를 구원하게 하였다.][
  + 왕은 신라에 침입한 왜를 물리쳤다.
]
#gd_card("comp_src", "사료", "원문을 그대로 읽혀야 할 때", ```typ
#comp_src[광개토 대왕릉비][왕이 보병과 기병 5만을 보내어 신라를 구원하게 하였다.][
  + 왕은 신라에 침입한 왜를 물리쳤다.
]
```, gd_panel({ counter("box-자료").update(0); ex_src }, dims: h => (
  ("m", "a", 5, 12), ("m", "b", 50, 6), ("m", "c", 50, 15, 17.5),
  ("v", 173, 0, 3, "3"), ("v", 173, 9, 12, "3"),
)), gd_spec([a 이름], [사료의 이름], [b 원문], [바탕체. 고치지 않고 옮김], [c 해석], [항목으로 씀], [번호], [`comp_data`와 이어짐]))

#let ex_sol = comp_exmpl(uses: [지수법칙 (p. 3)])[0000학년도 \ 모의평가 00번][$2^(1/2) times 8^(1/2)$의 값은?][
  / $8^(1/2) = 2^(3/2)$: 밑을 2로 통일
  / $2^(1/2) times 2^(3/2) = 4$: 지수끼리 더함
]
#gd_card("comp_exmpl", "예제와 해설", "문제를 풀이까지 보여 줄 때", ```typ
#comp_exmpl(uses: [지수법칙 (p. 3)])[0000학년도 \ 모의평가 00번][$2^(1/2) times 8^(1/2)$의 값은?][
  / $8^(1/2) = 2^(3/2)$: 밑을 2로 통일
  / $2^(1/2) times 2^(3/2) = 4$: 지수끼리 더함
]
```, gd_panel({ counter("box-예제").update(0); ex_sol }, dims: h => {
  let b = gd_hgt(comp_box("예제", kind: "line", num: true, pad_y: 3mm)[0000학년도 \ 모의평가 00번][$2^(1/2) times 8^(1/2)$의 값은?])
  (("m", "a", 5, 12), ("m", "b", 5, b + 9mm), ("m", "c", 45, b + 20mm),
  ("v", 173, b, b + 3mm, "3"), ("v", 173, b + 3mm, h, "해설 높이"),
  ("h", auto, 45, 50, "5"))
}), gd_spec(
  [a 출처], [기출이면 시행 정보. ` \ `로 줄바꿈], [b 해설], [포인트 글자. 단계나 글로 씀],
  [c 세로선], [0.3mm 포인트 색. 글에서 5mm 왼쪽], [활용 개념], [`uses`. 빼도 됨. 해설 끝에 8pt],
))


#gd_card("comp_tip", "Tip", "선생님이 말로 덧붙인 조언", ```typ
#comp_tip[높은 확률로 이 중 한두 가지는 출제된다.]
```, gd_panel(comp_tip[높은 확률로 이 중 한두 가지는 출제된다.]), gd_spec([선], [없음. 박스가 아니라 말이기 때문], [머리], [`#comp_note("주의")[…]`처럼 바꿈]))

#page_break

#let ex_prob = { comp_prob(start: 10)[
  + (고구려 / 백제 / 신라)는 웅진, 사비로 천도하였다.
  + (고구려 / 백제 / 신라)는 골품제를 운영하였다.
]; comp_ans(start: 10)[백제][신라][신라][발해][발해] }
#gd_card("comp_prob, comp_ans", "확인문제와 정답", "문제가 모두 끝난 뒤에 정답", ```typ
#comp_prob(start: 10)[
  + (고구려 / 백제 / 신라)는 웅진, 사비로 천도하였다.
  + (고구려 / 백제 / 신라)는 골품제를 운영하였다.
]
#comp_ans(start: 10)[백제][신라][신라][발해][발해]
```, gd_panel(ex_prob, dims: h => (
  ("m", "a", 50, 3), ("m", "b", 5, h - 6mm),
  ("v", 173, 6, 12, "6"), ("h", auto, 50, 60, "10"), ("h", auto, 75, 95, "20"),
)), gd_spec([a 번호], [`start`부터 이어짐], [b 정답], [한 줄에 다섯. 칸 20mm, 사이 5mm]))

= 관계와 그림

#let ex_rel = { diag_rel[거듭제곱근][지수의 확장][지수함수]; diag_rel(sign: "=")[$a$의 $n$제곱근][$x^n = a$의 근] }
#gd_card("diag_rel", "관계", "순서(→)나 같은 뜻(=)을 한 줄로", ```typ
#diag_rel[거듭제곱근][지수의 확장][지수함수]
#diag_rel(sign: "=")[$a$의 $n$제곱근][$x^n = a$의 근]
```, gd_panel(ex_rel, dims: h => (("v", 173, 0, 9, "9"), ("h", auto, 50, 53, "3"))), gd_spec([개수], [2개부터. 120mm를 넘으면 다음 줄로], [테두리], [0.18mm 회색], [칸 사이], [5mm], [길면], [`diag_flow`로]))

#let ex_flow = diag_flow[
  / 문장: 의미와 역할을 찾는다.
  / 덩잇글: 문장 사이의 관계를 본다.
  / 문단: 서술 방식을 잡는다.
]
#gd_card("diag_flow", "흐름", "순서가 있고 단계마다 설명도 있을 때", ```typ
#diag_flow[
  / 문장: 의미와 역할을 찾는다.
  / 덩잇글: 문장 사이의 관계를 본다.
  / 문단: 서술 방식을 잡는다.
]
```, gd_panel(ex_flow, dims: h => (
  ("m", "a", 48, h / 2),
  ("v", 173, 0mm, h, "가장 긴 단계"),
  ("h", auto, 48, 50, "2"), ("h", auto, 50, 90, "40"),
)), gd_spec(
  [a 세로선], [0.3mm 회색. 글에서 2mm 왼쪽], [단계], [2\~5개. 폭 60 / 40 / 30 / 25mm],
))




#let ex_tree = diag_tree[
  - $n$의 홀짝
    - 짝수
      - $a > 0$이면 2개
      - $a < 0$이면 없음
    - 홀수
      - 항상 1개
]
#gd_card("diag_tree", "갈라지는 트리", "먼저 따질 것이 있고 답에 따라 갈라질 때", ```typ
#diag_tree[
  - $n$의 홀짝
    - 짝수
      - $a > 0$이면 2개
      - $a < 0$이면 없음
    - 홀수
      - 항상 1개
]
```, gd_panel(ex_tree, dims: h => (("m", "a", 50, h / 2), ("v", 173, 1.5, 10.5, "9"), ("v", 173, 19.5, 22.5, "3"), ("h", auto, 70, 85, "15"))), gd_spec(
  [a 뿌리], [하나. 굵게], [한계], [3층까지. 끝은 6개쯤이 보기 좋음], [가지], [0.3mm. 포인트 색 60%], [입력], [`-`를 두 칸씩 들여씀],
))

#page_break

#let ex_nest = diag_nest[
  - 실수
    - 유리수
      - 정수
      - 정수가 아닌 유리수
    - 무리수
]
#gd_card("diag_nest", "속하는 트리", "무엇 안에 무엇이 들어 있는지", ```typ
#diag_nest[
  - 실수
    - 유리수
      - 정수
      - 정수가 아닌 유리수
    - 무리수
]
```, gd_panel(ex_nest, dims: h => (("v", 173, 0, 6, "6"), ("h", auto, 50, 60, "10"), ("h", auto, 60, 70, "10"))), gd_spec([들여쓰기], [한 층에 10mm], [한계], [4층까지]))



#let ex_plot = page_split(
  diag_plot(x => calc.pow(x, 4), x: (-1.62, 1.62), label: $y = x^4$,
    hlines: ((6, [$y = 6$]),), drops: ((1.565, $root(4, 6)$),), caption: [$n$이 짝수인 경우]),
  diag_plot(x => calc.pow(x, 5), x: (-1.475, 1.475), label: $y = x^5$,
    hlines: ((6, [$y = 6$]),), drops: ((1.431, $root(5, 6)$),), caption: [$n$이 홀수인 경우]),
)
#gd_card("diag_plot, page_split", "그래프와 두 단", "모양 자체가 뜻일 때. 둘씩 나란히", ```typ
#page_split(
  diag_plot(x => calc.pow(x, 4), x: (-1.62, 1.62), label: $y = x^4$,
    hlines: ((6, [$y = 6$]),), drops: ((1.565, $root(4, 6)$),), caption: [$n$이 짝수인 경우]),
  diag_plot(x => calc.pow(x, 5), x: (-1.475, 1.475), label: $y = x^5$,
    hlines: ((6, [$y = 6$]),), drops: ((1.431, $root(5, 6)$),), caption: [$n$이 홀수인 경우]),
)
```, gd_panel(ex_plot, dims: h => (
  ("m", "a", 74.5, 6.2, 3.5), ("m", "b", 50, 9.6), ("m", "c", 87, 20), ("m", "d", 50, 52),
  ("v", 173, 3, 54, "51"), ("h", auto, 50, 105, "55"), ("h", auto, 105, 115, "10"), ("h", auto, 115, 170, "55"),
)), gd_spec(
  [a `label`], [식의 이름], [b `hlines`], [`((높이, [글]),)` 가로 직선],
  [c `drops`], [`((x값, $글$),)` 점에서 내린 점선], [d `caption`], [그래프 아래 글],
  [`x`], [그리는 범위], [`points`], [`(1, 2)` 점만 찍을 $x$값],
  [`scale`], [`(10.2, 2.9)` 1눈금의 mm], [`origin`], [`(21, 24)` 원점의 자리],
  [쉼표], [항목이 하나여도 끝에 둠: `((6, [글]),)`], [`page_split`], [`#page_split[왼쪽][오른쪽]` 항목 묶음도 됨],
))

#page_break

= 표

#let ex_cmpr = tabl_cmpr(4)[구분][백제][고구려][신라][전성기 왕][근초고왕][광개토 대왕][진흥왕][제도][22담로][태학][화랑도]
#gd_card("tabl_cmpr", "견주는 표", "둘 이상을 같은 기준으로 견줄 때", ```typ
#tabl_cmpr(4)[구분][백제][고구려][신라][전성기 왕][근초고왕][광개토 대왕][진흥왕][제도][22담로][태학][화랑도]
```, gd_panel(ex_cmpr, dims: h => (
  ("v", 173, 0, 9, "9"), ("h", auto, 50, 70, "20"), ("h", auto, 75, 100, "25"), ("h", auto, 105, 130, "25"),
)), gd_spec([`(4)`], [열의 수. 폭을 정하려면 `((20mm, 1fr, 1fr))`], [채우기], [왼쪽에서 오른쪽, 위에서 아래], [선], [행 사이 0.12mm 회색만], [열 사이], [5mm]))



#let ex_clue = tabl_clue[밑이 다른 거듭제곱][가장 작은 밑으로 통일][$8^x = 2^(3x)$][거듭제곱근이 섞인 식][유리수인 지수로 고침][$root(3, a^2) = a^(2/3)$]
#gd_card("tabl_clue", "단서 표", "보이는 것에서 할 일을 떠올릴 때", ```typ
#tabl_clue[밑이 다른 거듭제곱][가장 작은 밑으로 통일][$8^x = 2^(3x)$][거듭제곱근이 섞인 식][유리수인 지수로 고침][$root(3, a^2) = a^(2/3)$]
```, gd_panel(ex_clue, dims: h => (
  ("v", 173, 0, 12, "12"), ("h", auto, 0, 40, "40"), ("h", auto, 45, 90, "45"), ("h", auto, 95, 170, "75"),
)), gd_spec([채우기], [`[보이는 것][떠올릴 것][예]`를 되풀이], [선], [행 사이와 위아래. 0.12mm 회색]))

#gd_title("page_break, page_cover", "새 쪽과 표지", "쪽은 넘치면 저절로 나뉜다")

#gd_rows((22mm, 1fr),
  [*새 쪽*], [`#page_break` 꼭 새 쪽에서 시작할 때만],
  [*표지*], [`#page_cover("01", [제목], [설명])` 교재만. 원고 맨 앞],
)

#page_break

= 수식

#gd_title("기본", "문장 속 식", "$와 식 사이를 붙인다. 문자의 곱은 띄어 쓴다")

#gd_math(
  `$a b$, $2 a$, $x^2$, $a_n$`,
  `$x^(-1)$, $a^(m/n)$, $a_(n+1)$`,
  `$a/b$, $(a+b)/2$`,
  `$sqrt(2)$, $root(3, x)$`,
  `$a times b$, $a div b$, $plus.minus 3$`,
  `$a != b$, $a <= b$, $a >= b$`,
  `$1, 2, dots.c, n$`,
)

#gd_title("math_tex, math_hwp", "받은 식 그대로", "옮겨 적지 않고 붙여 쓴다")

#gd_math(
  ```typ #math_tex(`\frac{-b \pm \sqrt{b^2-4ac}}{2a}`)```,
  ```typ #math_hwp("{-b +- sqrt {b^2 -4ac}} over {2a}")```,
)

#page_break

#gd_title("고등 수학", "함수, 극한, 적분, 집합", "")

#gd_math(
  `$sin theta$, $log_2 x$, $ln x$`,
  `$lim_(x -> 0) f(x)$`,
  `$sum_(k=1)^n a_k$`,
  `$integral_0^1 f(x) dif x$`,
  `$f'(x)$, $f''(x)$`,
  `$arrow(a) dot arrow(b)$, $abs(x)$`,
  `$overline(A B)$, $angle A B C$`,
  `$A union B$, $A inter B$, $x in A$`,
  `$vec(delim: "(", a, b)$, $binom(n, r)$`,
  `$cases(x &quad (x >= 0), -x &quad (x < 0))$`,
)

#gd_title("대학 수학", "행렬, 편미분, 중적분", "")

#gd_math(
  `$mat(1, 2; 3, 4)$, $det A$`,
  `$partial f \/ partial x$, $nabla times F$`,
  `$integral.double_D f dif A$, $integral.cont_C F$`,
  `$RR$, $CC$, $cal(F)$, $hat(x)$, $dot(q)$`,
  `$forall epsilon > 0, space exists delta$`,
  `$3 thin upright("m/s")$`,
)

#page_break

= 오류

#gd_title("오류 글이 나올 때", "", "")

#gd_rows((60mm, 1fr),
  `unknown variable: ab`, [문자 둘을 붙여 썼다. `$a b$`로 띄운다],
  `unclosed delimiter`, [괄호나 `$`를 닫지 않았다. 바로 앞 박스의 `]`부터 본다],
  `file not found`, [폴더가 아니라 파일만 열었거나, 첫 줄의 경로가 다르다],
  [서체 "…"를 찾지 못했습니다], [`fonts` 폴더에 파일이 있는지 보고 VS Code를 새로고침한다],
  [박스 머리 이름이 너무 깁니다], [40mm까지 된다. 한글 14자쯤],
)

#gd_title("오류 없이 모양이 이상할 때", "", "")

#gd_rows((60mm, 1fr),
  [물결표가 사라진다], [`\~`로 쓴다: `0\~2초`],
  [`#` `*` `_` `$` `@`가 사라진다], [앞에 `\`를 붙인다: `\#`],
  [식이 혼자 가운데로 간다], [`$ a $`처럼 띄웠다. `$a$`로 붙인다],
  [선이 하나 더 보인다], [단계 사이의 선은 저절로 들어간다. `sep: false`로 끈다],
  [식 하나만 모양이 다르다], [엔진이 모르는 문법이라 Typst가 그렸다],
)

#page_break

= 한 장 명령표

#gd_rows((32mm, 62mm, 1fr), tall: 0.85mm,
  `page_hdout`, `.with(subject:, unit:)`, [유인물 (handout)],
  `page_cover`, `("01", [제목], [설명])`, [표지 (cover)],
  `page_break`, [], [새 쪽 (break)],
  `page_split`, `[왼쪽][오른쪽]`, [두 단 (split)],
  `comp_box`, `("머리", kind:, num:)[…]`, [모든 박스의 바탕 (box)],
  `comp_line`, [박스나 본문의 어디든], [가로선 (line)],
  `comp_fill`, `[감쌀 것]`, [회색 바탕 (fill)],
  `comp_cncpt`, `[이름][조건][본문]`, [교과서 개념 (concept)],
  `comp_indir`, `[이름][조건][본문]`, [교과서 간접 (indirect)],
  `comp_prop`, `[이름][조건][본문]`, [성질 (property)],
  `comp_deriv`, `[이름][조건][/ 식: 근거]`, [유도 (derivation)],
  `comp_data`, `[이름][조건][본문]`, [자료 (data)],
  `comp_skill`, `[이름][조건][본문]`, [실전 개념 (skill)],
  `comp_idea`, `[이름][조건][본문]`, [실전 발상 (idea)],
  `comp_goal`, `[+ 목표]`, [학습 목표 (goal)],
  `comp_src`, `[이름][원문][+ 해석]`, [사료 (source)],
  `comp_tip`, `[말]`, [Tip],
  `comp_solv`, `("머리", uses: [])[출처][문제][해설]`, [문제와 해설의 바탕 (solve)],
  `comp_note`, `("머리")[말]`, [선 없는 말의 바탕 (note)],
  `comp_exmpl`, `(uses: [])[출처][문제][해설]`, [예제 (example)],
  `comp_prob`, `(start: 1)[+ 문제]`, [확인문제 (problem)],
  `comp_ans`, `(start: 1)[답][답]`, [정답 (answer)],
  `diag_rel`, `(sign: "=")[가][나]`, [관계 (relation)],
  `diag_flow`, `[/ 단계: 설명]`, [흐름 (flow)],
  `diag_tree`, `[- 뿌리]`, [갈라지는 트리 (tree)],
  `diag_nest`, `[- 뿌리]`, [속하는 트리 (nested)],
  `diag_plot`, `(x => 식, label: $ $)`, [그래프 (plot)],
  `tabl_cmpr`, `(4)[칸][칸]…`, [견주는 표 (compare)],
  `tabl_clue`, `[신호][발상][예]`, [단서 표 (clue)],
  `text_small`, `[글]`, [작은 보조 글 (small)],
  `text_mark`, `("머리")`, [소주제 뒤 딱지의 바탕 (mark)],
  `text_exam`, [소주제 이름 뒤에], [실전 표시 (exam)],
  `math_tex`, raw("(`\\frac{a}{b}`)"), [LaTeX],
  `math_hwp`, `("{a} over {b}")`, [한/글 수식],
)
