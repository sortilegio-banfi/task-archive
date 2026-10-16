#import "template.typ": *
#set text(lang: "en")

#statement[
An unusually large consumption of bottled water has been registered because of
WEOI 2026 in Luxembourg. Therefore an infinite supply of this precious resource
was about to enter the city but it fell disastrously into the river! It's Kim's
task to retrieve as much water as possible.

#figure(
  image("villoresi.jpg", width: 70%),
  caption: "The river before the disaster."
)

The river flows regularly and Kim has the next $N$ minutes, numbered from $0$ to
$N - 1$, available to retrieve the bottles. During the $i$-th minute Kim may
choose to retrieve exactly $A_i$ water bottles from the river. If he does not
recover those bottles the river will drag them away and they will become
unretrievable.

To aid him in his task, he has a complex machine that takes exactly $K$ minutes
to move the water bottles from the river to his van. In other words, if he
chooses to use the machine in minute $i$ he will obtain $A_i$ water bottles and
will once again be able to use the machine from minute $i + K$ onwards.

Help Kim by finding in which minutes he must use the machine to maximize the
number of retrieved water bottles!

#warn[
  In all subtasks of this task it is possible to obtain a partial score by only
  determining the maximum number of retrievable water bottles. Please refer to
  the "*Scoring*" section for further details.
]

#implementation

You will have to submit a single `.cpp` source file.

#note[
  Among this task's attachments, you will find a template #raw(task_name
  + ".cpp") with a sample implementation.
]

You will have to implement the following function:
#signatures((
    ("cpp", "pair<int, vector<int>> raccogli(int N, int K, vector<int> A);"),
))

- The integer $N$ represents the number of available minutes.
- The integer $K$ represents the cooldown between each use of the machine.
- The array $A$, indexed from $0$ to $N - 1$, describes the number of water
  bottles that can be retrieved during each minute.
- This function must return the pair $(S, R)$ that represents the answer to the
  problem.
  - The integer $S$ represents that maximum number of water bottles that Kim can
    recover.
  - The array $R$ of length $M$ describes the minutes in which Kim uses the
    machine: to obtain $S$ bottles Kim must use the machine in
    minute $R_j$ for each $0 <= j < M$.

#samplegrader
Among this task's attachments you will find a simplified version of the grader
used during evaluation, which you may use to test your solutions locally. The
sample grader reads data from #raw(infile), calls the function `raccogli`, and
writes back to #raw(outfile) using the following format.

#inputformat(```
N K
A[0] A[1] ... A[N-1]
```)

#outputformat(```
S
M R[0] R[1] ... R[M-1]
```)

Where $(S, R)$ is the pair returned from the function `raccogli`, and $M$ is the
length of array $R$.

#constraints
- $1 <= N <= constraint.MAXN$.
- $1 <= K <= N$.
- $0 <= A_i <= constraint.MAXA$ for each $0 <= i < N$.
- All input values are integers.

#scoring
Your program will be tested against several test cases grouped in subtasks. The
score associated with a subtask will be the minimum score obtained across its
tests multiplied by the subtask's value, rounded to the nearest integer.

#subtasks((
  subtask => [Samples.],
  subtask => [$A_i >= A_(i+1)$ for each $0 <= i < N-1$.],
  subtask => [$N <= subtask.MAXN$, $A_i <= subtask.MAXA$ for each $0 <= i < N$.
    ],
  subtask => [$N <= subtask.MAXN$.],
  subtask => [No additional constraints.],
))

The score of each test is assigned in the following way.
- $1$ if the function `raccogli` correctly returns the maximum integer $S$
  obtainable and any valid array $R$.
- $0.6$ if the function `raccogli` correctly returns only the maximum integer
  $S$ obtainable.
- $0$ otherwise.

#examples()

#explanation

#let striped_pattern = tiling(
  size: (15pt, 15pt),
  relative: "parent",
  {
    place(rect(width: 100%, height: 100%, fill: red.lighten(50%)))
    place(polygon(
      fill: luma(250),
      (0pt, 7.5pt),
      (7.5pt, 0pt),
      (15pt, 0pt),
      (0pt, 15pt),
    ))

    place(polygon(
      fill: luma(250),
      (15pt, 7.5pt),
      (7.5pt, 15pt),
      (15pt, 15pt),
    ))
  }
)

#let ok(x) = table.cell(str(x), fill: green.lighten(50%))
#let rm(x) = table.cell(str(x), fill: striped_pattern)

In the *first sample test*, $N = 6$ and $K = 3$. The only optimal solution
consists in retrieving bottles during minutes $1$ and $5$ to obtain $6 + 7 = 13$
water bottles.

#figure(
  table(
    columns: 6 * (30pt,),
    rows: (30pt),
    align: center + horizon,
    stroke: 0.1pt + black,
    fill: luma(250),

    [2], ok(6), rm(4), rm(1), [3], ok(7)
  )
)

In the *second sample test*, $N = 7$ and $K = 3$. There are multiple optimal
solutions, for example:
- retrieving bottles during minutes $0$, $3$, and $6$;
- retrieving bottles during minutes $0$ and $4$.

#figure(
  table(
    columns: 7 * (30pt,),
    rows: (30pt),
    align: center + horizon,
    stroke: 0.1pt + black,
    fill: luma(250),

    ok(20), rm(15), rm(15), ok(10), rm(10), rm(5), ok(0)
  )
)

#figure(
  table(
    columns: 7 * (30pt,),
    rows: (30pt),
    align: center + horizon,
    stroke: 0.1pt + black,
    fill: luma(250),

    ok(20), rm(15), rm(15), [10], ok(10), rm(5), rm(0)
  )
)

] //statement
