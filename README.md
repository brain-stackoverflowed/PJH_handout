# PJH_handout

글만 쓰면 자리와 간격이 맞는 한국어 유인물이 나오는 [Typst](https://typst.app) 틀입니다.

![예제](docs/images/examples.png)

- 박스, 표, 흐름, 트리, 그래프, 예제와 해설을 명령 한 줄로 넣습니다.
- 간격, 선, 글자 크기는 틀이 정합니다. 원고에 mm나 색을 적지 않습니다.
- 수식은 `$x^2$`처럼 쓰고, LaTeX와 한/글 수식도 붙여 넣을 수 있습니다.
- 서체가 모두 들어 있어 따로 설치할 것이 없습니다.

치수까지 보려면 [docs/document.pdf](docs/document.pdf), 완성된 원고는 [examples](examples) 폴더에 있습니다.

## 차례

1. [처음 10분](#처음-10분)
2. [원고의 뼈대](#원고의-뼈대)
3. [무엇을 쓸까](#무엇을-쓸까)
4. [글](#글)
5. [박스](#박스)
6. [문제와 해설](#문제와-해설)
7. [관계와 그림](#관계와-그림)
8. [표](#표)
9. [수식](#수식)
10. [내 것으로 바꾸기](#내-것으로-바꾸기)
11. [오류가 날 때](#오류가-날-때)
12. [명령표](#명령표)

## 처음 10분

1. [VS Code](https://code.visualstudio.com)를 설치하고, 왼쪽의 확장(네모 네 개)에서 **Tinymist Typst**를 찾아 설치합니다.
2. 이 페이지의 초록색 **Code → Download ZIP**으로 받아 압축을 풉니다.
3. VS Code에서 **파일 → 폴더 열기**로 그 폴더를 엽니다. 파일이 아니라 폴더를 열어야 합니다.
4. `start.typ`을 열어 글을 고치고 저장(Ctrl+S)합니다. 같은 폴더에 `start.pdf`가 생깁니다.

새 유인물은 `start.typ`을 복사해서 시작합니다.

## 원고의 뼈대

```typst
#import "/pjh_hdout.typ": *
#show: page_hdout.with(subject: "한국사", unit: "2. 삼국의 발전", digits: "body")

= 단원 제목

== 1.1 소주제 이름

본문을 씁니다.
```

위의 두 줄은 늘 맨 앞에 둡니다. 괄호 안은 필요한 것만 적습니다.

| 이름 | 값 | 하는 일 |
|---|---|---|
| `subject`, `unit` | `"한국사"` | 쪽 머리의 과목과 단원 |
| `paper` | `"A4"` `"B5"` `"A5"` | 판형 |
| `digits` | `"math"` `"body"` | 본문 속 숫자의 서체. 수학은 `"math"`, 나머지는 `"body"` |
| `logo` | `"3학년 2반"` | 쪽 머리 오른쪽의 이름 |
| `lang` | `"ko"` `"en"` | "조건", "해설"처럼 저절로 들어가는 말의 언어 |

강의 요약은 `pjh_note.typ`와 `page_note`로 시작합니다. 모양은 같고 정의, 정리, 증명 박스가 들어 있습니다.

## 무엇을 쓸까

위에서부터 묻고, 처음 "예"가 나온 것을 씁니다. 모두 아니면 본문으로 씁니다.

| 묻는 것 | 쓸 것 |
|---|---|
| 문제를 풀이까지 보여 주는가 | [`comp_exmpl`](#문제와-해설) |
| 원문이나 자료를 읽는가 | [`comp_src`, `comp_data`](#만들어-둔-박스) |
| 결론을 얻는 과정이 필요한가 | [`comp_deriv`](#만들어-둔-박스) |
| 답에 따라 갈라지는가 | [`diag_tree`](#갈라지는-트리-diag_tree) |
| 무엇 안에 무엇이 속하는가 | [`diag_nest`](#속하는-트리-diag_nest) |
| 둘 이상을 같은 기준으로 견주는가 | [`tabl_cmpr`](#견주는-표-tabl_cmpr) |
| 순서가 있고 단계마다 설명도 있는가 | [`diag_flow`](#흐름-diag_flow) |
| 순서나 같은 뜻뿐인가 | [`diag_rel`](#관계-diag_rel) |
| 다시 찾아볼 결론인가 | [`comp_box`](#박스) |
| 나란한 사실이 여럿인가 | [목록](#글) |

소주제 하나에는 핵심 하나만 둡니다. 무엇을 왜 보는지 한두 문장으로 열고, 위에서 고른 것 하나를 놓습니다.

## 글

```typst
== 1.1 전성기의 조건

세 나라는 *한강 유역*을 차지한 순서대로 전성기를 맞았다. _순서를 기억한다._
- 백제: 4세기 근초고왕
- 고구려: 5세기 장수왕

=== 작은 제목
+ 순서가 있으면 `+`를 쓴다.
+ 번호는 저절로 붙는다. #text_small[작은 보조 글]
```

<img src="docs/images/text.png" width="774" alt="text 결과">

| 쓰는 것 | 결과 |
|---|---|
| `=` `==` `===` | 단원, 소주제, 작은 제목 |
| `*글*` | 굵게. 새 용어 |
| `_글_` | 밑줄. 한 쪽에 두 곳까지가 좋습니다 |
| `-` / `+` | 글머리표 / 번호. 두 칸 들여 쓰면 안쪽 목록 |
| 빈 줄 | 새 문단 |
| ` \ ` | 줄바꿈 |
| `== 1-1 이름 #text_exam` | 소주제 옆에 "실전" 딱지. 다른 말은 `#text_mark("심화")` |

소주제 번호는 `1-1`, `1.1`, `1.`, `제1절`, `1강`을 알아보고 색을 넣습니다.

## 박스

박스는 모두 `comp_box` 하나로 만듭니다. 첫 칸에 머리 이름을 적고, 이어서 `[이름][조건][본문]`을 씁니다. 이름과 조건은 빼도 됩니다.

```typst
#comp_box("정리")[근과 계수의 관계][$a != 0$][
  + $alpha + beta = -b/a$
  + $alpha beta = c/a$
]
#comp_box("실험", kind: "gray", num: true)[용수철 진자][추의 질량을 바꾸며 주기를 잰다.]
#comp_box("전략", kind: "line")[문자 줄이기][미지수의 수와 식의 수를 먼저 센다.]
```

<img src="docs/images/box.png" width="774" alt="box 결과">

| 값 | 하는 일 |
|---|---|
| `kind: "solid"` | 포인트 색 면. 기본값 |
| `kind: "gray"` | 회색 면. 찾아보는 자료 |
| `kind: "line"` | 테두리. 문제를 푸는 것 |
| `num: true` | 같은 머리 이름끼리 1, 2, 3을 붙임 |
| `cond_head: "전제"` | "조건" 자리의 말을 바꿈 |
| `fill: true` | 박스 전체를 회색 바탕으로 |
| `sep: false` | 단계 사이의 선을 저절로 긋지 않음 |

반 쪽보다 긴 박스는 다음 쪽으로 이어집니다.

### 선과 회색 바탕

`#comp_line`은 가로선, `#comp_fill[…]`은 회색 바탕입니다. 박스, 해설, 본문 어디에나 넣을 수 있고 간격은 저절로 맞습니다.

```typst
#comp_box("핵심")[비문의 활용][
  비문에 나오는 세력과 연도를 먼저 표시한다.
  #comp_line
  그다음 누가 누구를 도왔는지 본다.
  #comp_fill[신라 구원은 *400년*이다.]
  같은 시기의 백제는 왜와 손을 잡았다.
]
```

<img src="docs/images/linefill.png" width="774" alt="linefill 결과">

### 만들어 둔 박스

머리 이름을 미리 정해 둔 박스입니다. 쓰는 법은 `comp_box`와 같습니다.

```typst
#comp_deriv[거듭제곱근의 곱][$a>0, space b>0$][
  / $(root(n,a) root(n,b))^n = a b$: 지수법칙
  / $root(n,a) root(n,b) = root(n, a b)$: 양의 $n$제곱근은 하나
]
#comp_src[광개토 대왕릉비][왕이 보병과 기병 5만을 보내어 신라를 구원하게 하였다.][
  + 왕은 신라에 침입한 왜를 물리쳤다.
]
```

<img src="docs/images/preset.png" width="774" alt="preset 결과">

`/ 식: 근거`로 쓰면 번호가 붙은 단계가 됩니다. `comp_src`는 `[이름][원문][해석]`을 받습니다.

| `pjh_hdout.typ` | 머리 이름 | `pjh_note.typ` | 머리 이름 |
|---|---|---|---|
| `comp_cncpt` | 교과서 개념 | `comp_def` | 정의 1 |
| `comp_indir` | 교과서 간접 | `comp_thm` | 정리 1 |
| `comp_prop` | 성질 | `comp_cor` | 따름정리 1 |
| `comp_goal` | 학습 목표 | `comp_prf` | 증명 |
| `comp_deriv` | 유도 | `comp_ex` | 예 1 |
| `comp_data`, `comp_src` | 자료 1 | `comp_data` | 자료 1 |
| `comp_skill` | 실전 개념 | `comp_exer` | 연습 1 (풀이가 붙음) |
| `comp_idea` | 실전 발상 | `comp_warn` | 주의 |

## 문제와 해설

```typst
#comp_exmpl(uses: [지수법칙 (3쪽)])[2점 문항][$2^(1/2) times 8^(1/2)$의 값은?][
  / $8^(1/2) = 2^(3/2)$: 밑을 2로 통일
  / $2^(1/2) times 2^(3/2) = 4$: 지수끼리 더함
]
#comp_tip[밑이 다르면 가장 작은 밑으로 맞춘다.]
```

<img src="docs/images/exmpl.png" width="774" alt="exmpl 결과">

`[출처][문제][해설]` 차례입니다. `head: "기출"`, `sol_head: "풀이"`로 이름을 바꿀 수 있습니다.

```typst
#comp_prob(start: 10)[
  + (고구려 / 백제 / 신라)는 웅진, 사비로 천도하였다.
  + (고구려 / 백제 / 신라)는 골품제를 운영하였다.
]
#comp_ans(start: 10)[백제][신라]
```

<img src="docs/images/prob.png" width="774" alt="prob 결과">

## 관계와 그림

### 관계 `diag_rel`

```typst
#diag_rel[한강 확보][대중국 교류][왕권 강화]
#diag_rel(sign: "=")[$a$의 $n$제곱근][$x^n = a$의 근]
```

<img src="docs/images/rel.png" width="572" alt="rel 결과">

### 흐름 `diag_flow`

단계마다 설명이 있을 때 씁니다. 2~5단계입니다.

```typst
#diag_flow[
  / 결성: 433년. 남진에 맞섬
  / 강화: 493년. 혼인 동맹
  / 결렬: 553년. 한강 하류를 두고 다툼
]
```

<img src="docs/images/flow.png" width="572" alt="flow 결과">

### 갈라지는 트리 `diag_tree`

`-`를 두 칸씩 들여 씁니다. 3층까지입니다.

```typst
#diag_tree[
  - $n$의 홀짝
    - 짝수
      - $a > 0$이면 2개
      - $a < 0$이면 없음
    - 홀수
      - 항상 1개
]
```

<img src="docs/images/tree.png" width="572" alt="tree 결과">

### 속하는 트리 `diag_nest`

```typst
#diag_nest[
  - 실수
    - 유리수
      - 정수
      - 정수가 아닌 유리수
    - 무리수
]
```

<img src="docs/images/nest.png" width="572" alt="nest 결과">

### 그래프 `diag_plot`

폭이 55mm라서 `page_split`으로 둘씩 나란히 놓습니다.

```typst
#page_split(
  diag_plot(x => calc.pow(x, 4), x: (-1.62, 1.62), label: $y = x^4$,
    hlines: ((6, [$y = 6$]),), drops: ((1.565, $root(4, 6)$),), caption: [짝수 차수]),
  diag_plot(x => calc.pow(x, 5), x: (-1.475, 1.475), label: $y = x^5$,
    hlines: ((6, [$y = 6$]),), drops: ((1.431, $root(5, 6)$),), caption: [홀수 차수]),
)
```

<img src="docs/images/plot.png" width="572" alt="plot 결과">

| 값 | 하는 일 |
|---|---|
| `x: (-1.6, 1.6)` | 그리는 범위 |
| `label`, `caption` | 식의 이름, 아래에 붙는 글 |
| `hlines: ((높이, [글]),)` | 가로 직선 |
| `drops: ((x값, $글$),)` | 점에서 x축으로 내린 점선 |
| `points: (1, 2)` | 점만 찍을 x값 |
| `scale: (10.2, 2.9)`, `origin: (21, 24)` | 1눈금의 크기와 원점의 자리(mm) |

항목이 하나뿐이어도 `((6, [글]),)`처럼 끝에 쉼표를 둡니다.

## 표

### 견주는 표 `tabl_cmpr`

괄호 안은 열의 수입니다. 칸은 왼쪽에서 오른쪽, 위에서 아래로 채웁니다.

```typst
#tabl_cmpr(4, fill_row: 1)[구분][백제][고구려][신라][귀족 회의][정사암 회의][제가 회의][화백 회의][지방 행정][5방][#comp_fill[5부]][5주]
```

<img src="docs/images/cmpr.png" width="572" alt="cmpr 결과">

| 값 | 하는 일 |
|---|---|
| `fill_row: 1` | 첫 줄을 회색으로. 여러 줄은 `(1, 3)` |
| `fill_col: 2` | 둘째 열을 회색으로. 여러 열은 `(2, 3)` |
| `[#comp_fill[글]]` | 그 칸만 회색으로 |
| `tabl_cmpr((20mm, 1fr, 1fr))` | 열의 폭을 직접 정함 |

### 단서 표 `tabl_clue`

`[보이는 것][떠올릴 것][예]`를 되풀이합니다.

```typst
#tabl_clue[밑이 다른 거듭제곱][가장 작은 밑으로 통일][$8^x = 2^(3x)$][거듭제곱근이 섞인 식][유리수인 지수로 고침][$root(3, a^2) = a^(2/3)$]
```

<img src="docs/images/clue.png" width="774" alt="clue 결과">

### Typst 기본 표, 그림, 코드

Typst 문법이 그대로 됩니다.

````typst
#figure(image("/그림.png", width: 60mm), caption: [설명])
#figure(table(columns: 3, [방법], [구하는 것], [비용], [반복법], [하나], [작다]), caption: [비교])
글#footnote[각주]  #link("https://typst.app")[링크]
```py
print("코드")
```
````

## 수식

`$`와 식 사이를 붙이면 문장 속 식, 띄우면 가운데로 나오는 큰 식입니다. **문자의 곱은 띄어 씁니다.** `$ab$`는 오류이고 `$a b$`가 맞습니다.

```typst
$a b$, $x^2$, $a_n$, $x^(-1)$, $a^(m/n)$

$a/b$, $sqrt(2)$, $root(3, x)$, $a times b$, $plus.minus 3$

$a != b$, $a <= b$, $sin theta$, $log_2 x$, $f'(x)$

$lim_(x -> 0) f(x)$, $sum_(k=1)^n a_k$, $integral_0^1 f(x) dif x$

$arrow(a) dot arrow(b)$, $overline(A B)$, $A union B$, $A inter B$, $x in A$

$mat(1, 2; 3, 4)$, $cases(x &quad (x >= 0), -x &quad (x < 0))$

$partial f$, $nabla times F$, $RR$, $hat(x)$, $forall epsilon > 0$

#math_tex(`\frac{-b \pm \sqrt{b^2-4ac}}{2a}`)

#math_hwp("{-b +- sqrt {b^2 -4ac}} over {2a}")
```

<img src="docs/images/math.png" width="572" alt="math 결과">

마지막 두 줄은 LaTeX와 한/글 수식을 그대로 붙인 것입니다. 식에 번호를 붙이려면 원고 앞에 `#set math.equation(numbering: "(1)")`을 적습니다.

## 내 것으로 바꾸기

### 로고와 색

[src/config.typ](src/config.typ)만 고칩니다.

```typst
#let cfg_logo = "3학년 2반"
#let cfg_accent = rgb("#2F6DB5")
#let cfg_ink = rgb("#1F4F87")
```

간격과 선 굵기는 [src/tokens.typ](src/tokens.typ)에 모여 있습니다.

### 내 박스

원고 위쪽에 적으면 그 원고에서, `pjh_hdout.typ`에 적으면 모든 유인물에서 씁니다.

```typst
#let comp_exp = comp_box.with("실험", kind: "gray", num: true)

#comp_exp[단진자][실의 길이를 바꾸며 주기를 잰다.]
```

### 새 문서 종류

`pjh.typ`는 모든 문서의 바탕이고, `pjh_hdout.typ`와 `pjh_note.typ`는 거기에 이름만 붙인 것입니다. 같은 방법으로 새로 만듭니다.

```typst
// pjh_meet.typ
#import "pjh.typ": *
#let page_meet = page_base.with(paper: "A4")
#let comp_todo = comp_box.with("할 일", kind: "line", num: true)
#let comp_dcsn = comp_box.with("결정")
```

### AI에게 맡기기

[docs/ai_prompt.md](docs/ai_prompt.md)를 내용과 함께 주면 이 틀에 맞는 원고를 써 줍니다.

## 오류가 날 때

| 보이는 것 | 고치는 법 |
|---|---|
| `unknown variable: ab` | 문자 둘을 붙여 썼습니다. `$a b$`로 띄웁니다 |
| `unclosed delimiter` | 괄호나 `$`를 닫지 않았습니다. 바로 앞 박스의 `]`부터 봅니다 |
| `file not found` | 폴더가 아니라 파일만 열었습니다. **파일 → 폴더 열기**로 다시 엽니다 |
| 서체 "…"를 찾지 못했습니다 | `.vscode`와 `fonts` 폴더가 있는지 보고 VS Code를 다시 엽니다 |
| 박스 머리 이름이 너무 깁니다 | 한글 14자쯤까지 됩니다 |
| `~` `#` `*` `_` `$` `@`가 사라짐 | 앞에 `\`를 붙입니다. 예: `0\~2초` |
| 식이 혼자 가운데로 감 | `$ a $`처럼 띄웠습니다. `$a$`로 붙입니다 |

## 명령표

이름은 `종류_줄임말`입니다. 앞부분만 치면 VS Code가 목록을 보여 줍니다.

| 종류 | 명령 |
|---|---|
| `page_` 쪽 | `page_hdout` `page_note` 시작, `page_cover("01", [제목], [설명])` 표지, `page_break` 새 쪽, `page_split[왼쪽][오른쪽]` 두 단 |
| `comp_` 박스와 문제 | `comp_box` `comp_line` `comp_fill` `comp_exmpl` `comp_prob` `comp_ans` `comp_tip`, [만들어 둔 박스](#만들어-둔-박스) |
| `diag_` 관계와 그림 | `diag_rel` `diag_flow` `diag_tree` `diag_nest` `diag_plot` |
| `tabl_` 표 | `tabl_cmpr` `tabl_clue` |
| `text_` 글 | `text_small` `text_mark` `text_exam` |
| `math_` 수식 | `math_tex` `math_hwp` |

## 폴더

| 파일 | 하는 일 |
|---|---|
| `start.typ` | 여기서 시작합니다 |
| `pjh_hdout.typ`, `pjh_note.typ` | 학습 유인물, 강의 요약 |
| `pjh.typ`, `src/` | 바탕과 부품 |
| `fonts/` | 서체와 각각의 라이선스 |
| `examples/` | 수학, 한국사, 선형대수 원고와 PDF |
| `docs/` | 설명서 PDF, AI용 지침 |
| `engine/` | 수식 엔진의 C 원본. 고치지 않으면 볼 일이 없습니다 |

명령줄에서는 이렇게 만듭니다.

```sh
typst compile --root . --font-path fonts start.typ
```

## 알아 둘 점

- 본문 폭은 120mm로 고정입니다. 여러 단 편집이나 발표 자료에는 맞지 않습니다.
- 수식 배치는 한/글 2024의 결과를 재어 만든 엔진이 합니다. 엔진이 모르는 문법은 Typst가 대신 그립니다. 한글과컴퓨터와 관계없는 개인 프로젝트입니다.
- 바뀐 내용은 [CHANGELOG.md](CHANGELOG.md)에 있습니다. 예전 버전은 [Commits](../../commits/main)에서 볼 수 있습니다.

## 라이선스

코드는 [MIT](LICENSE)입니다. 서체는 각각의 라이선스를 따릅니다: [fonts/README.md](fonts/README.md)
