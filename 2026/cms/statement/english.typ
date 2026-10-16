#import "template.typ": *
#set text(lang: "en")

#statement[
The WEOI 2026 practice contest has just ended, so the organizers must compile
the final ranking. Unfortunately, they just realised that their code is
completely broken. They really need your help!

#figure(
  image("classifica.jpg", width: 70%),
  caption: "The current state of the ranking."
)

You must process a total of $Q$ submissions, numbered from $0$ to $Q - 1$, made
by $N$ contestants, numbered from $0$ to $N-1$, on $M$ tasks, numbered from $0$
to $M-1$. The $i$-th submission was sent by contestant $C_i$ on task $T_i$ and
scored $S_i$ points.

The score obtained by contestant $c$ on task $t$ is the maximum score they
achieved in any single submission on that task, or $0$ if no submission was made
by that contestant on that task. The final score of contestant $c$ is the sum of
scores they obtained across all tasks $0 <= t < M$.

The final ranking must be ordered by the total score of each contestant in
descending order. If multiple such orderings exist, any will be accepted.

Help them create the final ranking!

#implementation
You will have to submit a single `.cpp` source file.

#note[
  Among this task's attachments, you will find a template #raw(task_name
  + ".cpp") with a sample implementation.
]

You will have to implement the following function:
#signatures((
    ("cpp", "vector<pair<int, int>> stila(int N, int M, int Q, vector<int> C,
        vector<int> T, vector<int> S);"),
))

- The integer $N$ represents the number of contestants.
- The integer $M$ represents the number of tasks.
- The integer $Q$ represents the number of submissions.
- The arrays $C$, $T$, and $S$, indexed from $0$ to $Q - 1$, describe the
  submissions, the $i$-th of which was sent by contestant $C_i$ on task $T_i$
  and scored $S_i$ points.
- The function must return the final ranking in the form of the array $R$,
  indexed from $0$ to $N - 1$, where the $j$-th element describes the contestant
  who placed $j$-th through the pair $("contestant"_j, "score"_j)$.

#samplegrader
Among this task's attachments you will find a simplified version of the grader
used during evaluation, which you may use to test your solutions locally. The
sample grader reads data from #raw(infile), calls the function `stila`, and
writes back to #raw(outfile) using the following format.

#inputformat(```
N M Q
C[0] C[1] ... C[Q-1]
T[0] T[1] ... T[Q-1]
S[0] S[1] ... S[Q-1]
```)

#outputformat(```
contestant[0] score[0]
contestant[1] score[1]
...
contestant[N-1] score[N-1]
```)

Where $("contestant"_j, "score"_j) = R_j$, and $R$ is the array returned from
the function `stila`.

#constraints
- $1 <= N <= constraint.MAXN$.
- $1 <= M <= constraint.MAXM$.
- $N dot M <= constraint.MAXNM$.
- $0 <= Q <= constraint.MAXQ$.
- $0 <= C_i < N$ for each $0 <= i < Q$.
- $0 <= T_i < M$ for each $0 <= i < Q$.
- $0 <= S_i <= 100$ for each $0 <= i < Q$.
- All input values are integers.

#scoring
Your program will be tested against several test cases grouped in subtasks. In
order to obtain the score of a subtask, your program needs to correctly solve
all of its tests.

#subtasks((
  subtask => [Samples.],
  subtask => [Each pair $(C_i, T_i)$ is distinct and $S_i = 100$ for each $0 <=
    i < Q$.],
  subtask => [The scores obtained by the same contestant on the same task are
    non-decreasing.],
  subtask => [$N dot M <= subtask.MAXNM$ and $Q <= subtask.MAXQ$.],
  subtask => [$N <= subtask.MAXN$.],
  subtask => [No additional constraints.],
))

#examples()

#explanation

In both samples there are two contestants. Let contestant $0$ be Marco, and
contestant $1$ be Nicholas.

In the *first sample test*, there are $N = 2$ contestants, $M = 3$ tasks, and
$Q = 7$ submissions. The final scoreboard is the following.

#figure(
  table(
    columns: 6,
    align: center,
    stroke: 0.1pt + black,
    fill: (x, y) => { if y == 0 { luma(240) } else { luma(250) } },

    table.header(
      [*Position*], [*Contestant*], [*Task 0*], [*Task 1*], [*Task 2*],
      [*Score*]
    ),

    [0], [Marco],    [100], [100], [100], [300],
    [1], [Nicholas], [73],  [100], [0],   [173],
  )
)

In the *second sample test*, $N = 2$, $M = 2$, and $Q = 3$. The final scoreboard
is the following.

#figure(
  table(
    columns: 5,
    align: center,
    stroke: 0.1pt + black,
    fill: (x, y) => { if y == 0 { luma(240) } else { luma(250) } },

    table.header(
      [*Position*], [*Contestant*], [*Task 0*], [*Task 1*], [*Score*]
    ),

    [0], [Nicholas], [100], [100], [200],
    [1], [Marco],    [0],   [100], [100],
  )
)

] //statement
