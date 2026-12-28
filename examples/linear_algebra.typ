#import "../pjh_note.typ": *
#show: page_note.with(subject: "선형대수", unit: "5장 고윳값과 대각화", digits: "math")
#set math.equation(numbering: "(1)")

= 고윳값과 대각화

== 5.1 고윳값의 뜻

행렬 $A$가 어떤 벡터의 방향을 바꾸지 않을 때, 그 벡터를 *고유벡터*라 한다.#footnote[eigen은 독일어로 ‘고유한’이라는 뜻이다.]

$ A bold(v) = lambda bold(v) quad (bold(v) != bold(0)) $ <eq-eig>

#comp_def[고윳값][$A$는 $n times n$ 행렬][
  #ref(<eq-eig>)을 만족하는 $lambda$를 $A$의 고윳값이라 한다.
]

#comp_thm[특성방정식][
  + $det(A - lambda I) = 0$
  #comp_line
  고윳값은 특성방정식의 근이다. 중근까지 세면 $n$개이다.
]

=== 계산 순서

+ 특성방정식을 푼다.
+ 고윳값마다 $(A - lambda I) bold(v) = bold(0)$의 해를 구한다.
  - 해 공간의 차원이 기하적 중복도이다.
  - 대수적 중복도보다 클 수 없다.

#comp_ex[$2 times 2$ 행렬][$A = mat(2, 1; 1, 2)$][
  / $det(A - lambda I) = (2 - lambda)^2 - 1$: 특성다항식
  / $lambda = 1, 3$: 고윳값
]

== 5.2 수치로 구하기

큰 행렬은 특성방정식을 풀지 않고 반복법을 쓴다. #ref(<tab-method>)은 두 방법을 견준 것이다.

```python
import numpy as np
A = np.array([[2, 1], [1, 2]])
w, V = np.linalg.eig(A)   # 고윳값, 고유벡터
```

#figure(table(columns: (30mm, 1fr, 1fr),
  [방법], [구하는 것], [비용],
  [거듭제곱법], [가장 큰 고윳값 하나], [한 번에 $n^2$],
  [QR 알고리즘], [모든 고윳값], [약 $10 n^3$],
), caption: [고윳값을 구하는 방법]) <tab-method>

#comp_warn[대칭이 아닌 행렬은 고윳값이 복소수일 수 있다.]

#comp_exer[확인 문제][$A = mat(0, -1; 1, 0)$의 고윳값을 구하여라.][
  $lambda^2 + 1 = 0$이므로 $lambda = plus.minus i$이다. $A$는 평면을 90도 돌리는 행렬이라 방향이 그대로인 실수 벡터가 없다.
]
