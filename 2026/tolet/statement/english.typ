#import "template.typ": *
#set text(lang: "en")

#statement[

Luxair just bought a new fleet of Tolet-737 planes which must pass a safety
inspection before being allowed to fly commercially. As this aircraft model is
not particularly well known for its lovely scent, the company would like to
minimize the planes' smell to pass the inspection.

#figure(
  image("tolet.jpg", width: 70%),
  caption: "The Tolet-737 aircraft in action."
)

They bought $N$ planes, the $i$-th of which initially smells $P_i$ k
#footnote[The unit of measurement k is defined as $"kW" / "W"$ and kW has
been previously defined in a task from Pre-OII 2018.]. The total _smell of the
fleet_ is defined as the maximum smell of any single plane. The inspector will
visit on day $T$, by which time the smell of the fleet must have been minimized.

To do so, during each day Luxair is allowed to fly at most $K$ distinct planes
from the fleet, each of which will lose $1$ k of smell. This limit has been
imposed by Air Traffic Control so as to not impede normal traffic. *Note that a
plane can never have a negative smell.*

You will have to process $Q$ *independent* scenarios, in the $j$-th of which you
will be given two integers $k_j$ and $t_j$. For each scenario, you must find the
minimum smell of the fleet after $T = t_j$ days, being allowed to fly at most
$K = k_j$ planes each day.

#implementation
You will have to submit a single `.cpp` source file.

#note[
  Among this task's attachments, you will find a template #raw(task_name
  + ".cpp") with a sample implementation.
]

You will have to implement the following functions:
#signatures((
    ("cpp", "void acquista(int N, vector<int> P);"),
))

- The integer $N$ represents the number of aircraft.
- The array $P$, indexed from $0$ to $N - 1$, describes the initial smell of
  each plane.
- This function will be called exactly once at the start of your program's
  execution.

#signatures((
    ("cpp", "int ispeziona(int K, int T);"),
))

- The integer $K$ represents the maximum number of aircraft that are allowed to
  fly each day.
- The integer $T$ represents the number of days you have to prepare for the
  inspection.
- This function will be called exactly $Q$ times, and must return the minimum
  smell of the fleet that Luxair can obtain.

#samplegrader
Among this task's attachments you will find a simplified version of the grader
used during evaluation, which you may use to test your solutions locally. The
sample grader reads data from #raw(infile), calls the functions `acquista` and
`ispeziona`, and writes back to #raw(outfile) using the following format.

#inputformat(```
N Q
P[0] P[1] ... P[N-1]
k[0] t[0]
k[1] t[1]
...
k[Q-1] t[Q-1]
```)

#outputformat(```
M[0]
M[1]
...
M[Q-1]
```)

Where $M_j$ is the value returned from the $j$-th call to the function
`ispeziona`.

#constraints
- $1 <= N <= constraint.MAXN$.
- $1 <= Q <= constraint.MAXQ$.
- $0 <= P_i <= constraint.MAXP$ for each $0 <= i < N$.
- $0 <= k_j <= N$ for each $0 <= j < Q$.
- $0 <= t_j <= constraint.MAXT$ for each $0 <= j < Q$.
- All input values are integers.

#scoring
Your program will be tested against several test cases grouped in subtasks. In
order to obtain the score of a subtask, your program needs to correctly solve
all of its tests.

#subtasks((
  subtask => [Samples.],
  subtask => [$N <= subtask.MAXN$, $Q <= subtask.MAXQ$, and $t_j <=
    subtask.MAXT$ for each $0 <= j < Q$.],
  subtask => [$Q <= subtask.MAXQ$, $k_j <= subtask.MAXK$ and $t_j <=
    subtask.MAXT$ for each $0 <= j < Q$.],
  subtask => [$Q <= subtask.MAXQ$, $k_j <= subtask.MAXK$ and $t_j <=
    subtask.MAXT$ for each $0 <= j < Q$.],
  subtask => [$N <= subtask.MAXN$ and $Q <= subtask.MAXQ$.],
  subtask => [$Q <= subtask.MAXQ$.],
  subtask => [No additional constraints.],
))

#examples()

#explanation

In the *first sample test*, there are $N = 6$ planes and $Q = 3$ scenarios. A
possible strategy for the first two scenarios follows. It can be shown that the
answer obtained  is optimal.

#let striped_pattern = tiling(
  size: (15pt, 15pt),
  relative: "parent",
  {
    place(rect(width: 100%, height: 100%, fill: luma(240)))
    place(polygon(
      fill: luma(250),
      (0pt, 7.5pt), (7.5pt, 0pt), (15pt, 0pt), (0pt, 15pt),
    ))
    place(polygon(
      fill: luma(250),
      (15pt, 7.5pt), (7.5pt, 15pt), (15pt, 15pt),
    ))
  }
)

#figure(
  table(
    columns: (4em, 16em, 12em),
    align: center,
    stroke: 0.1pt + black,
    fill: (x, y) => { if y == 0 { luma(240) } else { luma(250) } },

    table.header([*Day*], [*Smells*], [*Planes flown*]),

    [0], [`P = [3, 1, 4, 1, 5, 9]`], [`[1, 3, 5]`],
    [1], [`P = [3, 0, 4, 0, 5, 8]`], [`[2, 5]`],
    [2], [`P = [3, 0, 3, 0, 5, 7]`], table.cell(fill: striped_pattern)[],
  ),
  caption: [First sample test, scenario $0$ ($K = 3$, $T = 2$)],
)

#figure(
  caption: [First sample test, scenario $1$ ($K = 2$, $T = 5$)],
  table(
    columns: (4em, 16em, 12em),
    align: center,
    stroke: 0.1pt + black,
    fill: (x, y) => { if y == 0 { luma(240) } else { luma(250) } },

    table.header([*Day*], [*Smells*], [*Planes flown*]),

    [0], [`P = [3, 1, 4, 1, 5, 9]`], [`[5]`],
    [1], [`P = [3, 1, 4, 1, 5, 8]`], [`[4, 5]`],
    [2], [`P = [3, 1, 4, 1, 4, 7]`], [`[1, 5]`],
    [3], [`P = [3, 0, 4, 1, 4, 6]`], [`[5]`],
    [4], [`P = [3, 0, 4, 1, 4, 5]`], [`[2, 5]`],
    [5], [`P = [3, 0, 3, 1, 4, 4]`], table.cell(fill: striped_pattern)[],
  ),
)
] //statement
