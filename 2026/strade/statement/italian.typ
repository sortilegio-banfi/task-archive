#import "template.typ": *
#import "@preview/fletcher:0.5.8" as fletcher: diagram, node, edge
#set text(lang: "it")

#statement[

Terminata la gara ufficiale delle WEOI 2026, gli intrepidi contestant italiani
decidono di tornare all'ostello a piedi, preferendo una passeggiata rigenerante
al posto dei mezzi pubblici. Non avevano considerato, però, che a causa del
caldo atroce le strade più assolate sarebbero diventate inagibili a mezzi privi
di aria condizionata, quindi tornare indietro potrebbe rivelarsi del tutto
impossibile.

// #figure(
//   image("immagine.jpg", width: 70%),
//   caption: "Didascalia."
// )

La rete stradale lussemburghese ancora attraversabile da esseri umani è
rappresentata da $N$ incroci, numerati da $0$ a $N - 1$, collegati da $M$
strade, numerate da $0$ a $M - 1$. La sede di gara si trova vicino all'incrocio
$0$, mentre l'ostello si trova vicino all'incrocio $N - 1$.

Per ottimizzare il flusso del traffico il governo ha deciso di assegnare una
direzione ad ogni strada, tuttavia, grazie ai _poteri_ di Marco, il gruppo può
attraversare le strade al contrario.

In quanto percorrere le strade nel verso opposto, anche se a piedi, non è ben
visto, ogni volta che lo fanno la loro _sospettosità_ (inizialmente pari a $0$)
aumenta in maniera via via più rapida:
- alla prima trasgressione *consecutiva*, la sospettosità incrementa di $1$;
- alla seconda trasgressione *consecutiva*, la sospettosità incrementa di $2$;
- alla $c$-esima trasgressione *consecutiva*, la sospettosità incrementa di $c$.

In particolare, dopo un movimento nel verso corretto, *la successiva
trasgressione aumenterà la sospettosità solamente di $1$*. Inoltre, il percorso
che scelgono *non* deve essere necessariamente semplice, possono passare per la
stessa strada o incrocio più volte.

Dato che la legge proibisce di avere una sospettosità maggiore di $K$, il gruppo
vuole sapere se è possibile raggiungere l'ostello mantenendola entro questa
soglia. Qualora ciò sia possibile, vorrebbero anche sapere la sospettosità
minima con cui possono arrivare alla destinazione se percorrono le strade in
maniera ottimale.

#implementation
Dovrai sottoporre un unico file, con estensione `.cpp`.

#note[
  Tra gli allegati di questo problema troverai il template #raw(task_name
  + ".cpp") con un esempio di implementazione.
]

Dovrai implementare la seguente funzione:
#signatures((
    ("cpp", "int desospettisciti(int N, int M, int K, vector<int> A, vector<int> B);"),
))

- L'intero $N$ rappresenta il numero di incroci.
- L'intero $M$ rappresenta il numero di strade.
- L'intero $K$ rappresenta la soglia di sospettosità che non deve essere
  superata.
- Gli array $A$ e $B$, indicizzati da $0$ a $M - 1$, descrivono le strade, la
  $i$-esima delle quali collega gli incroci $A_i$ e $B_i$. La direzione
  assegnata dal governo è $A_i -> B_i$.
- La funzione dovrà restituire la minima sospettosità ottenibile, o $-1$ se il
  gruppo non riesce a raggiungere la sua destinazione.

#samplegrader
Tra gli allegati relativi a questo problema, troverai una versione semplificata
del grader usato durante la correzione, che puoi usare per testare le tue
soluzioni in locale. Il grader di esempio legge i dati da #raw(infile), chiama
la funzione `desospettisciti`, e scrive su #raw(outfile), secondo il seguente
formato.

#inputformat(```
N M K
A[0] B[0]
A[1] B[1]
...
A[M-1] B[M-1]
```)

#outputformat("S")

Dove $S$ è il valore restituito dalla funzione `desospettisciti`.

#constraints
- $2 <= N <= constraint.MAXN$.
- $0 <= M <= constraint.MAXM$.
- $0 <= K <= constraint.MAXK$.
- $0 <= A_i, B_i < N$ per ogni $0 <= i < M$.
- Tutti i valori in input sono interi.

#scoring
Il tuo programma verrà testato su diversi casi di test raggruppati in subtask.
Per ottenere il punteggio relativo ad un subtask, è necessario risolvere
correttamente tutti i test che lo compongono.

#subtasks((
  subtask => [Esempi.],
  subtask => [$N <= subtask.MAXN$, $M <= subtask.MAXM$, e $K <= subtask.MAXK$.],
  subtask => [$N <= subtask.MAXN$, $M <= subtask.MAXM$, e $K <= subtask.MAXK$.],
  subtask => [$N <= subtask.MAXN$, $M <= subtask.MAXM$, e $K <= subtask.MAXK$.],
  subtask => [$N <= subtask.MAXN$, $M <= subtask.MAXM$, e $K <= subtask.MAXK$.],
  subtask => [$M = N - 1$ e $(A_i, B_i) = (i, i + 1)$ o $(i + 1, i)$ per ogni
      $0 <= i < M$.],
  subtask => [Nessuna limitazione aggiuntiva.],
))

#examples()

#explanation

Nel *primo* e nel *secondo caso di esempio*, un possibile percorso ottimale è
$0 -> 2 <- 5 -> 3 <- 7$. La sospettosità ottenuta da questo percorso è $S = 0 +
1 + 0 + 1 = 2$, che è accettabile nel primo caso in cui $K = 2$, ma non nel
secondo dove $K = 1$.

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

Nel *terzo caso di esempio*, un possibile percorso ottimale è $0 <- 1 <- 4 <- 2
-> 6$ la cui sospettosità è $S = 1 + 2 + 3 + 0 = 6$. Dato che $6 = S <= K = 10$,
questo percorso è accettabile.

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
