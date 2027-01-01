// 서체. 수식 서체를 바꾸려면 config.typ의 cfg_font만 바꾼다
// engine이 있는 것(open, hwp_mid, hwp_thin)은 수식 엔진(hwpeq.wasm)으로 짠다. 나머지는 Typst가 짠다
// open은 공개 서체만 쓴다. hwp_thin은 한/글을 산 컴퓨터의 HYHWPEQ.TTF, hwp_mid는 그것을 조금 굵힌 PJH_HwpEQ_Mid.ttf가 있어야 한다
#import "config.typ": cfg_font, cfg_src
#let font_default = cfg_font

// 새 서체는 한 줄을 더하고 그 이름을 위에 적는다. 파일을 새로 넣었으면 VS Code를 새로고침한다.
//   face       수식의 뼈대. 이름에 Math가 붙은 수식용 서체만 된다 (괄호, 분수, 근호, 글자, 숫자)
//   name_face  sin, log, lim과 점 이름 AB에만 쓸 서체. 수식용이 아니어도 된다. 없으면 none
//   size       본문 글자에 대한 비율
//   wght       서체에 있는 굵기
//   extra      획을 덧그려 굵게 하는 양. 크롬 같은 뷰어는 얇은 덧획을 부풀리므로 되도록 0em으로 두고 굵은 서체를 쓴다
//   tight_sup  true면 지수와 첨자에 본문 글자를 줄여 쓴다 (수능 방식)
#let font_table = (
  hwp_thin: (engine: "HyhwpEQ", face: "PJH Suneung Math", name_face: none, size: 1.08em, wght: 400, extra: 0em, tight_sup: true),
  hwp_mid: (engine: "PJH HwpEQ Mid", face: "PJH Suneung Math Mid", name_face: none, size: 1.08em, wght: 400, extra: 0em, tight_sup: true),
  open: (engine: "PJH Open EQ", face: "PJH Suneung Math Mid", name_face: none, size: 1.08em, wght: 400, extra: 0em, tight_sup: true),
  ncm: (face: "New Computer Modern Math", name_face: none, size: 1.08em, wght: 400, extra: 0em, tight_sup: false),
  suneung: (face: "PJH Suneung Math", name_face: none, size: 1.08em, wght: 400, extra: 0em, tight_sup: true),
  suneung_mid: (face: "PJH Suneung Math Mid", name_face: none, size: 1.08em, wght: 400, extra: 0em, tight_sup: true),
  suneung_soft: (face: "PJH Suneung Math", name_face: none, size: 1.08em, wght: 400, extra: 0.015em, tight_sup: true),
  ncm_bold: (face: "New Computer Modern Math", name_face: none, size: 1.08em, wght: 450, extra: 0em, tight_sup: true),
  times: (face: "STIX Two Math", name_face: none, size: 1.04em, wght: 400, extra: 0em, tight_sup: false),
)
// 한글 서체. 본문 서체는 400, 600, 700, 800 굵기가 모두 있어야 한다
#let font_body = "Pretendard"
#let font_src = cfg_src

#let get_font(name) = {
  let val = font_table.at(name, default: none)
  if val == none { panic("mathfont \"" + name + "\"는 없습니다. 쓸 수 있는 이름: " + font_table.keys().join(", ")) }
  val
}
// 서체 파일이 없으면 다른 서체로 조용히 바뀌는 대신 멈춘다
#let chk_font(name) = context {
  let wid(f) = measure(text(font: f, fallback: false, size: 100pt, "Wmil")).width
  if wid(name) == 0pt { panic("서체 \"" + name + "\"를 찾지 못했습니다. fonts 폴더에 파일을 넣었는지, 이름이 맞는지 확인하세요") }
}
