// PJH 디자인 시스템 v5.0 - 바탕
// 모든 문서가 함께 쓰는 모양과 규칙만 있다. 머리 이름처럼 문서마다 다른 것은 자식 파일이 정한다
//   pjh.typ → pjh_hdout.typ (유인물) → 원고
//
// 이름은 종류_줄임말
//   page_ 쪽   comp_ 박스와 문제   para_ 문단과 노트   diag_ 관계와 그림   tabl_ 표   text_ 글   math_ 수식
// 색, 간격, 선 굵기는 src/tokens.typ, 서체는 src/fonts.typ에서 바꾼다

#import "src/page.typ": page_base, page_cover, page_break, page_split
#import "src/comp.typ": comp_box, comp_line, comp_fill, comp_solv, comp_note, comp_prob
#import "src/para.typ": para_base, para_main, para_sub, para_mid, para_half, para_side, para_right, para_memo, para_fill, para_why, para_open, para_tree, para_stem, para_leaf
#import "src/diag.typ": diag_rel, diag_flow, diag_tree, diag_nest, diag_plot
#import "src/tabl.typ": tabl_cmpr, tabl_clue
#import "src/text.typ": text_small, text_mark, text_orig, text_num
#import "src/hwpeq.typ": math_tex, math_hwp, tex_to_hwp, bb, cal, scr, frak, sans, mono, bold, upright, italic
