#import "template.typ": *
#set text(lang: "it")

#statement[
A causa delle WEOI 2026 in Lussemburgo è stato registrato un notevolissimo
aumento nell'ordinazione e nel consumo di bottigliette di acqua. Un carico
praticamente infinito di questa preziosa risorsa stava per entrare in città
quando cade disastrosamente nel fiume! Diventa compito di Kim recuperarne quanto
più possibile.

#figure(
  image("villoresi.jpg", width: 70%),
  caption: "Il fiume prima del disastro."
)

Il fiume scorre a ritmo regolare e Kim ha a disposizione i prossimi $N$ minuti,
numerati da $0$ a $N-1$, per recuperare le bottigliette di acqua. Nell'$i$-esimo
minuto Kim potrà raccogliere esattamente $A_i$ bottiglie che, se non le
raccoglie in quell'esatto minuto, verranno trascinate via e non potrà più
recuperarle.

Per recuperare le bottigliette ha a disposizione un complicato macchinario che
ci mette esattamente $K$ minuti a spostare le bottigliette dal fiume al suo
furgone. In altre parole, se decide di utilizzare il macchinario nel minuto $i$
otterrà $A_i$ bottigliette e potrà azionare nuovamente il macchinario dal minuto
$i + K$ in avanti.

Aiuta Kim trovando in quali minuti deve azionare il macchinario per massimizzare
il numero di bottigliette recuperate!

#warn[
  In tutti i subtask di questo problema è possibile ottenere un punteggio
  parziale trovando soltanto il massimo numero di bottigliette recuperabili.
  Consulta la sezione "*Assegnazione del punteggio*" per avere maggiori
  dettagli.
]

#implementation
Dovrai sottoporre un unico file, con estensione `.cpp`.

#note[
  Tra gli allegati di questo problema troverai il template #raw(task_name
  + ".cpp") con un esempio di implementazione.
]

Dovrai implementare la seguente funzione:
#signatures((
    ("cpp", "pair<int, vector<int>> raccogli(int N, int K, vector<int> A);"),
))

- L'intero $N$ rappresenta il numero di minuti a disposizione.
- L'intero $K$ rappresenta il tempo che deve trascorrere al minimo tra ogni
  utilizzo del macchinario.
- L'array $A$, indicizzato da $0$ a $N-1$, descrive il numero di bottiglie
  che possono essere raccolte ogni minuto.
- La funzione dovrà restituire la coppia $(S, R)$ che rappresenta la risposta al
  problema.
  - L'intero $S$ rappresenta il massimo numero di bottigliette che Kim può
    recuperare.
  - L'array $R$ di lunghezza $M$ descrive i minuti in cui Kim aziona il
    macchinario: per ottenere $S$ bottigliette Kim deve
    azionare il macchinario in ogni minuto $R_j$ per ogni $0 <= j < M$.

#samplegrader
Tra gli allegati relativi a questo problema, troverai una versione semplificata
del grader usato durante la correzione, che puoi usare per testare le tue
soluzioni in locale. Il grader di esempio legge i dati da #raw(infile), chiama
la funzione `raccogli`, e scrive su #raw(outfile), secondo il seguente formato.

#inputformat(```
N K
A[0] A[1] ... A[N-1]
```)

#outputformat(```
S
M R[0] R[1] ... R[M-1]
```)

Dove $(S, R)$ è la coppia restituita dalla funzione `raccogli`, e $M$ è la
lunghezza dell'array $R$.

#constraints
- $1 <= N <= constraint.MAXN$.
- $1 <= K <= N$.
- $0 <= A_i <= constraint.MAXA$ per ogni $0 <= i < N$.
- Tutti i valori in input sono interi.

#scoring
Il tuo programma verrà testato su diversi casi di test raggruppati in subtask.
Il punteggio relativo ad un subtask è uguale al minimo punteggio ottenuto nei
test che lo compongono moltiplicato per il valore del subtask, arrotondato
all'intero più vicino.

#subtasks((
  subtask => [Esempi.],
  subtask => [$A_i >= A_(i+1)$ per ogni $0 <= i < N-1$.],
  subtask => [$N <= subtask.MAXN$, $A_i <= subtask.MAXA$ per ogni $0 <= i < N$.
    ],
  subtask => [$N <= subtask.MAXN$.],
  subtask => [Nessuna limitazione aggiuntiva.],
))

Il punteggio per ogni test è assegnato nel seguente modo.
- $1$ se la funzione `raccogli` restituisce correttamente il massimo intero $S$
  ottenibile e un qualsiasi array $R$ valido.
- $0.6$ se la funzione `raccogli` restituisce correttamente soltanto il
  massimo intero $S$ ottenibile.
- $0$ altrimenti.
Dove $(S, R)$ è la coppia restituita dalla funzione `raccogli`.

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

Nel *primo caso di esempio*, $N = 6$ e $K = 3$. L'unica soluzione ottimale è
raccogliere le bottigliette nei minuti $1$ e $5$, ottenendo $6 + 7 = 13$
bottigliette.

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

Nel *secondo caso di esempio*, $N = 7$ e $K = 3$. Ci sono più soluzioni
ottimali, tra cui:
- raccogliere le bottigliette nei minuti $0$, $3$, e $6$;
- raccogliere le bottigliette nei minuti $0$ e $4$.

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
