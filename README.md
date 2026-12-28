# pjh-handout

글만 쓰면 자리와 간격이 맞는 한국어 유인물이 나오는 [Typst](https://typst.app) 틀입니다.

![예제](docs/images/examples.png)

- 소주제, 박스, 표, 흐름, 트리, 그래프, 예제와 해설을 명령 한 줄로 넣습니다.
- 간격, 선, 글자 크기는 틀이 정합니다. 원고에 mm나 색을 적지 않습니다.
- 수식은 `$x^2$`처럼 쓰고, LaTeX와 한/글 수식도 그대로 붙여 넣을 수 있습니다.
- 서체가 모두 들어 있어 따로 설치할 것이 없습니다.

## 처음 10분

1. [VS Code](https://code.visualstudio.com)를 설치하고, 확장에서 **Tinymist Typst**를 찾아 설치합니다.
2. 이 페이지의 **Code → Download ZIP**으로 받아 압축을 풉니다.
3. VS Code에서 **파일 → 폴더 열기**로 그 폴더를 엽니다. 파일이 아니라 폴더를 열어야 합니다.
4. `start.typ`을 열어 글을 고치고 저장하면 `start.pdf`가 생깁니다.

자세한 설명은 **[docs/document.pdf](docs/document.pdf)** 에 있습니다. 모든 명령의 모양, 치수, 입력이 그림과 함께 나옵니다.

## 이렇게 씁니다

```typst
#import "/pjh_hdout.typ": *
#show: page_hdout.with(subject: "한국사", unit: "2. 삼국의 발전", digits: "body")

== 1.1 전성기의 조건

세 나라는 *한강 유역*을 차지한 순서대로 전성기를 맞았다.

#comp_box("핵심")[비문의 활용][
  비문에 나오는 세력과 연도를 먼저 표시한다.
  #comp_line
  신라 구원은 400년이다.
]
```

## 무엇이 들어 있나

| 파일 | 하는 일 |
|---|---|
| `start.typ` | 여기서 시작합니다. 복사해서 새 원고를 만듭니다 |
| `pjh_hdout.typ` | 학습 유인물. `page_hdout`으로 시작 |
| `pjh_note.typ` | 강의 요약(정의, 정리, 증명). `page_note`로 시작 |
| `pjh.typ` | 두 문서의 바탕. 새 문서 종류를 만들 때 불러옵니다 |
| `src/config.typ` | 로고, 포인트 색, 서체 |
| `engine/` | 수식 엔진의 C 원본. 고치지 않으면 볼 일이 없습니다 |
| `examples/` | 수학, 한국사, 선형대수 원고와 PDF |
| `docs/ai_prompt.md` | AI에게 원고를 맡길 때 함께 주는 지침 |

## 색과 로고 바꾸기

`src/config.typ`만 고칩니다.

```typst
#let cfg_logo = "3학년 2반"
#let cfg_accent = rgb("#2F6DB5")
#let cfg_ink = rgb("#1F4F87")
```

## 명령줄에서 쓰기

```sh
typst compile --root . --font-path fonts start.typ
```

## 알아 둘 점

- 본문 폭은 120mm로 고정입니다. A4, B5, A5를 지원하고, 여러 단 편집이나 발표 자료에는 맞지 않습니다.
- 박스 머리 이름은 한글 14자쯤까지 됩니다.
- 수식 배치는 한/글 2024의 결과를 재어 만든 엔진(`src/hwpeq.wasm`)이 합니다. 엔진이 모르는 문법은 Typst가 대신 그립니다. 한글과컴퓨터와 관계없는 개인 프로젝트입니다.

## 라이선스

코드는 [MIT](LICENSE)입니다. 서체는 각각의 라이선스를 따릅니다: [fonts/README.md](fonts/README.md)
