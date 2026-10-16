#import "template.typ": *
#import "@preview/fletcher:0.5.8" as fletcher: diagram, node, edge
#set text(lang: "en")

#statement[

After the official WEOI 2026 contest, the adventurous Italian contestants choose
to return to the Youth Hostel by foot, preferring an invigorating walk to public
transport. However, they did not consider that the most sunny roads had become
unusable without the luxury of air conditioning, so getting back might not be
possible.

// #figure(
//   image("immagine.jpg", width: 70%),
//   caption: "Didascalia."
// )

The parts of the Luxembourgish road network that are still passable can be
represented by $N$ intersections, numbered from $0$ to $N - 1$, connected by $M$
roads, numbered from $0$ to $M - 1$. The contest hall is located near
intersection $0$, whereas the Youth Hostel is near intersection $N - 1$.

To optimize the flow of traffic, the government has decided to assign a
direction to each road, however, thanks to Marco's _powers_, the group is able
to follow some roads backwards.

Since going backwards, even if on foot, is frowned upon, each time they do so
they will gain some _suspiciousness_ (which is initially $0$) in an
ever-increasing fashion:
- after their first *consecutive* transgression, their suspiciousness increases
  by $1$;
- after their second *consecutive* transgression, their suspiciousness increases
  by $2$;
- after their $c$-th *consecutive* transgression, their suspiciousness increases
  by $c$.

In particular, after moving in the correct direction, *their next transgression
will increase their suspiciousness by only $1$*. Furthermore, the path they
choose to take *does not need* to be necessarily simple. That is, they may pass
through the same road or intersection multiple times.

Since the law prohibits a suspiciousness greater than $K$, the group would like
to know if they can reach the Youth Hostel. If this is possible, they would also
like to determine the minimum possible suspiciousness required to reach their
destination by choosing their path optimally.

#implementation
You will have to submit a single `.cpp` source file.

#note[
  Among this task's attachments, you will find a template #raw(task_name
  + ".cpp") with a sample implementation.
]

You will have to implement the following function:
#signatures((
    ("cpp", "int desospettisciti(int N, int M, int K, vector<int> A, vector<int> B);"),
))

- The integer $N$ represents the number of intersections.
- The integer $M$ represents the number of roads.
- The integer $K$ represents the maximum allowed suspiciousness.
- The arrays $A$ and $B$, indexed from $0$ to $M - 1$, describe the roads, the
  $i$-th of which connects intersections $A_i$ and $B_i$. The government's
  assigned direction is $A_i -> B_i$.
- This function must return the minimum obtainable suspiciousness, or $-1$ if
  the group isn't able to reach its destination.

#samplegrader
Among this task's attachments you will find a simplified version of the grader
used during evaluation, which you may use to test your solutions locally. The
sample grader reads data from #raw(infile), calls the function
`desospettisciti`, and writes back to #raw(outfile) using the following format.

#inputformat(```
N M K
A[0] B[0]
A[1] B[1]
...
A[M-1] B[M-1]
```)

#outputformat("S")

Where $S$ is the value returned from the function `desospettisciti`.

#constraints
- $2 <= N <= constraint.MAXN$.
- $0 <= M <= constraint.MAXM$.
- $0 <= K <= constraint.MAXK$.
- $0 <= A_i, B_i < N$ for each $0 <= i < M$.
- All input values are integers.

#scoring
Your program will be tested against several test cases grouped in subtasks. In
order to obtain the score of a subtask, your program needs to correctly solve
all of its tests.

#subtasks((
  subtask => [Samples.],
  subtask => [$N <= subtask.MAXN$, $M <= subtask.MAXM$, and $K <= subtask.MAXK$.],
  subtask => [$N <= subtask.MAXN$, $M <= subtask.MAXM$, and $K <= subtask.MAXK$.],
  subtask => [$N <= subtask.MAXN$, $M <= subtask.MAXM$, and $K <= subtask.MAXK$.],
  subtask => [$N <= subtask.MAXN$, $M <= subtask.MAXM$, and $K <= subtask.MAXK$.],
  subtask => [$M = N - 1$ and $(A_i, B_i) = (i, i + 1)$ or $(i + 1, i)$ for each
      $0 <= i < M$.],
  subtask => [No additional constraints.],
))

#examples()

#explanation

In the *first* and *second sample tests*, a possible optimal path is $0 -> 2 <-
5 -> 3 <- 7$. The suspiciousness obtained by this path is $S = 0 + 1 + 0 + 1 =
2$, which is acceptable in the first test where $K = 2$, but not in the second
where $K = 1$.

#figure(
  diagram(
    node-stroke: 1pt + black,
    edge-stroke: 1pt + black,
    spacing: (1.6cm, 1.6cm),

    node((0.0, 0.0), [0], radius: 1.2em, name: <node-0>),
    node((0.0, 1.0), [2], radius: 1.2em, name: <node-2>),
    node((1.0, 0.5), [5], radius: 1.2em, name: <node-5>),
    node((2.0, 0.0), [3], radius: 1.2em, name: <node-3>),
    node((2.0, 1.0), [7], radius: 1.2em, name: <node-7>),

    edge(<node-5>, <node-2>, "-}>", 1, stroke: 1.2pt + red, dash: "dashed"),
    edge(<node-7>, <node-3>, "-}>", 1, stroke: 1.2pt + red, dash: "dashed"),
    edge(<node-5>, <node-3>, "-}>", 0, stroke: 1.2pt + blue),
    edge(<node-0>, <node-2>, "-}>", 0, stroke: 1.2pt + blue),
    edge(<node-7>, <node-5>, "-}>"),
    edge(<node-5>, <node-0>, "-}>"),

    node((3.0, 0.5), [4], radius: 1.2em, name: <node-4>),

    edge(<node-4>, <node-4>, "-}>", bend: 135deg),

    node((4.0, 0.0), [1], radius: 1.2em, name: <node-1>),
    node((4.0, 1.0), [6], radius: 1.2em, name: <node-6>),

    edge(<node-1>, <node-6>, "-}>", bend: 45deg),
    edge(<node-1>, <node-6>, "-}>", bend: -45deg),
  )
)

In the *third sample test*, a possible optimal path is $0 <- 1 <- 4 <- 2 -> 6$
which has a suspiciousness of $S = 1 + 2 + 3 + 0 = 6$. Since $6 = S <= K = 10$,
this path is acceptable.

#figure(
  diagram(
    node-stroke: 1pt + black,
    edge-stroke: 1pt + black,
    spacing: (1.6cm, 1.6cm),

    node((0.0, 0.0), [0], radius: 1.2em, name: <node-0>),
    node((1.0, 0.0), [1], radius: 1.2em, name: <node-1>),
    node((2.0, 0.0), [4], radius: 1.2em, name: <node-4>),
    node((0.0, 1.0), [5], radius: 1.2em, name: <node-5>),
    node((1.0, 1.0), [3], radius: 1.2em, name: <node-3>),
    node((3.0, 0.0), [2], radius: 1.2em, name: <node-2>),
    node((3.0, 1.0), [6], radius: 1.2em, name: <node-6>),

    edge(<node-4>, <node-1>, "-}>", 2, stroke: 1.2pt + red, dash: "dashed"),
    edge(<node-5>, <node-3>, "-}>"),
    edge(<node-2>, <node-4>, "-}>", 3, stroke: 1.2pt + red, dash: "dashed"),
    edge(<node-1>, <node-0>, "-}>", 1, stroke: 1.2pt + red, dash: "dashed"),
    edge(<node-2>, <node-6>, "-}>", 0, stroke: 1.2pt + blue),
    edge(<node-1>, <node-3>, "-}>"),
    edge(<node-0>, <node-5>, "-}>"),
    edge(<node-6>, <node-4>, "-}>"),
  )
)

] //statement
