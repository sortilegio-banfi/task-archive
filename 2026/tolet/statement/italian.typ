#import "template.typ": *
#set text(lang: "it")

#statement[

Luxair ha appena acquistato una nuova flotta di Tolet-737 che deve passare un
controllo di sicurezza prima di poter volare commercialmente. Dato che questo
modello non è particolarmente noto per il suo profumo, la compagnia vorrebbe
minimizzare la puzza dei suoi nuovi aeroplani per poter passare l'ispezione.

#figure(
  image("tolet.jpg", width: 70%),
  caption: "Un aeroplano Tolet-737."
)

La compagnia ha acquistato $N$ aeroplani, l'$i$-esimo dei quali inizialmente ha
una puzza pari a $P_i$ k #footnote[L'unità di misura k è definita come  $"kW" /
"W"$ e kW è stato già definito in un problema delle Pre-OII 2018.]. La _puzza
della flotta_ è definita come la massima puzza di un qualsiasi singolo
aeroplano. L'ispettore arriverà fra $T$ giorni entro cui la puzza della flotta
deve essere minimizzata.

Per fare ciò, ogni giorno Luxair potrà far volare al più $K$ aeroplani *distinti*,
ognuno dei quali perderà 1 k di puzza (questo limite è stato imposto dal
Controllo del Traffico Aereo per non impedire il normale traffico delle rotte
commerciali). *Nessun aeroplano può mai avere puzza negativa*, quindi un aereo con
$0$ k di puzza non può perderne.

Dovrai risolvere $Q$ scenari *indipendenti*, nel $j$-esimo dei quali ti verranno
forniti due interi $k_j$ e $t_j$. Per ogni scenario, dovrai trovare la minima
puzza della flotta che potrà essere raggiunta avendo a disposizione $T = t_j$
giorni in cui sarà possibile far volare al più $K = k_j$ aeroplani distinti al
giorno.

#implementation
Dovrai sottoporre un unico file, con estensione `.cpp`.

#note[
  Tra gli allegati di questo problema troverai il template #raw(task_name
  + ".cpp") con un esempio di implementazione.
]

Dovrai implementare le seguenti funzioni:
#signatures((
    ("cpp", "void acquista(int N, vector<int> P);"),
))

- L'intero $N$ rappresenta il numero di aeroplani.
- L'array $P$, indicizzato da $0$ a $N - 1$, descrive la puzza iniziale degli
  aeroplani.
- Questa funzione verrà chiamata esattamente una volta all'inizio del tuo
  programma.

#signatures((
    ("cpp", "int ispeziona(int K, int T);"),
))

- L'intero $K$ rappresenta il massimo numero di aeroplani che possono volare
  ogni giorno.
- L'intero $T$ rappresenta il numero di giorni a disposizione prima
  dell'ispezione.
- Questa funzione verrà chiamata esattamente $Q$ volte e dovrà restituire la
  minima puzza della flotta che Luxair potrà ottenere.

#samplegrader
Tra gli allegati relativi a questo problema, troverai una versione semplificata
del grader usato durante la correzione, che puoi usare per testare le tue
soluzioni in locale. Il grader di esempio legge i dati da #raw(infile), chiama
le funzioni `acquista` e `ispeziona`, e scrive su #raw(outfile), secondo il
seguente formato.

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

Dove $M_j$ è il valore restituito dalla $j$-esima chiamata alla funzione
`ispeziona`.

#constraints
- $1 <= N <= constraint.MAXN$.
- $1 <= Q <= constraint.MAXQ$.
- $0 <= P_i <= constraint.MAXP$ per ogni $0 <= i < N$.
- $0 <= k_j <= N$ per ogni $0 <= j < Q$.
- $0 <= t_j <= constraint.MAXT$ per ogni $0 <= j < Q$.
- Tutti i valori in input sono interi.

#scoring
Il tuo programma verrà testato su diversi casi di test raggruppati in subtask.
Per ottenere il punteggio relativo ad un subtask, è necessario risolvere
correttamente tutti i test che lo compongono.

#subtasks((
  subtask => [Esempi.],
  subtask => [$N <= subtask.MAXN$, $Q <= subtask.MAXQ$, e $t_j <=
    subtask.MAXT$ per ogni $0 <= j < Q$.],
  subtask => [$Q <= subtask.MAXQ$, $k_j <= subtask.MAXK$ e $t_j <=
    subtask.MAXT$ per ogni $0 <= j < Q$.],
  subtask => [$Q <= subtask.MAXQ$, $k_j <= subtask.MAXK$ e $t_j <=
    subtask.MAXT$ per ogni $0 <= j < Q$.],
  subtask => [$N <= subtask.MAXN$ e $Q <= subtask.MAXQ$.],
  subtask => [$Q <= subtask.MAXQ$.],
  subtask => [Nessuna limitazione aggiuntiva.],
))

#examples()

#explanation

Nel *primo caso di esempio* ci sono $N = 6$ aeroplani e $Q = 3$ scenari. Sotto
verrà mostrata una possibile strategia per i primi due scenarii. Può essere
dimostrato che la risposta ottenuta in tutti gli scenari è ottimale.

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
    columns: (6em, 16em, 12em),
    align: center,
    stroke: 0.1pt + black,
    fill: (x, y) => { if y == 0 { luma(240) } else { luma(250) } },

    table.header([*Giorno*], [*Puzze*], [*Aeroplani in volo*]),

    [0], [`P = [3, 1, 4, 1, 5, 9]`], [`[1, 3, 5]`],
    [1], [`P = [3, 0, 4, 0, 5, 8]`], [`[2, 5]`],
    [2], [`P = [3, 0, 3, 0, 5, 7]`], table.cell(fill: striped_pattern)[],
  ),
  caption: [Primo caso di esempio, scenario $0$ ($K = 3$, $T = 2$)],
)

#figure(
  caption: [Primo caso di esempio, scenario $1$ ($K = 2$, $T = 5$)],
  table(
    columns: (6em, 16em, 12em),
    align: center,
    stroke: 0.1pt + black,
    fill: (x, y) => { if y == 0 { luma(240) } else { luma(250) } },

    table.header([*Giorno*], [*Puzze*], [*Aeroplani in volo*]),

    [0], [`P = [3, 1, 4, 1, 5, 9]`], [`[5]`],
    [1], [`P = [3, 1, 4, 1, 5, 8]`], [`[4, 5]`],
    [2], [`P = [3, 1, 4, 1, 4, 7]`], [`[1, 5]`],
    [3], [`P = [3, 0, 4, 1, 4, 6]`], [`[5]`],
    [4], [`P = [3, 0, 4, 1, 4, 5]`], [`[2, 5]`],
    [5], [`P = [3, 0, 3, 1, 4, 4]`], table.cell(fill: striped_pattern)[],
  ),
)
] //statement
