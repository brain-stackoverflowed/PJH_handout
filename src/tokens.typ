// 값: 길이(len_), 색(clr_), 판형. 바꿀 값은 여기와 fonts.typ에만 있다
#let len_unit = 5mm
#let len_line = 6mm
#let len_col = len_unit * 4
#let len_in = len_line / 2   // 3mm
#let len_gap = len_line   // 6mm
#let len_sect = len_line * 2   // 12mm
#let len_head = 45mm
#let len_body = 120mm

// 선 굵기(thk_)
#let thk_head = 0.7mm    // 쪽 머리 선
#let thk_bar = 0.3mm     // 세로 구분선, 트리 가지
#let thk_box = 0.18mm    // 박스 위아래, 테두리 라벨, 관계 칸
#let thk_under = 0.14mm  // 밑줄
#let thk_row = 0.12mm    // 행 사이 가로선. 단계와 표. 색은 clr_line
#let thk_plot = 0.35mm   // 그래프 곡선
// 세로 구분선에서 글까지
#let len_barflow = 2mm        // 흐름의 단계 사이. 보조 회색
#let len_barsol = len_unit    // 해설 왼쪽. 포인트 색
#let len_fill = len_unit / 2  // 회색 바탕이 글 왼쪽으로 나가는 폭. 글의 시작선은 그대로다

#let clr_text = rgb("#3C3C3C")
#let clr_sub = rgb("#6D6E71")
#let clr_line = rgb("#9C9C9C")
#let clr_fill = rgb("#F1F2F2")   // 회색 바탕. 하나만 쓴다
#let clr_aux = rgb("#808285")
#let clr_logo = rgb("#231F20")

#let paper_table = (
  A4: (wid: 210mm, hgt: 297mm, cols: 7),
  B5: (wid: 182mm, hgt: 257mm, cols: 6),
  A5: (wid: 148mm, hgt: 210mm, cols: 5),
)

// 쪽 설정(st_)
#let st_conf = state("conf", (:))
// 박스 안에 저절로 들어가는 말
#let word_table = (
  ko: (cond: "조건", sol: "해설", uses: "활용 개념"),
  en: (cond: "Given", sol: "Solution", uses: "See"),
)
#let get_word(k) = context { let s = st_conf.get(); word_table.at(s.at("lang", default: "ko"), default: word_table.en).at(k) }
// strict: true일 때만 멈추는 규칙
#let chk_rule(broken, msg) = if broken { place(context if st_conf.get().at("strict", default: false) { panic(msg) }) }
#let len_eq = 0.09em             // 수식과 바로 뒤에 붙는 한글(조사) 사이에 더하는 틈
