#import "template.typ": *
#set text(lang: "it")

#statement[
Arrivati al _Villaggio delle Prugne_ - dove si trova la sede dell'ACTS - Matteo
e Nicholas scoprono che l'associazione ha organizzato dei giochi rompighiaccio
per introdurli agli altri associati.

Il primo di questi giochi è un torneo a squadre di _Sasso, Carta, Forbice_ a cui
partecipano $N$ persone - indicizzate da 0 a $N - 1$ - ognuna con una mossa
preferita tra `'S'` (sasso), `'C'` (carta) e `'F'` (forbice).

Inizialmente ogni persona è in una squadra diversa. Inoltre sono così tanto
affezionati alla loro mossa preferita che la usano in ogni partita a cui
partecipano.

#figure(
  image("sede.jpg", width: 70%),
  caption: "La sede dell'associazione."
)

Nel corso del torneo succedono $Q$ eventi, di due tipi:
1. `sfida(a, b)`. Le squadre a cui appartengono le persone $a$ e $b$ si sfidano.
2. `allea(a, b)`. Le squadre a cui appartengono le persone $a$ e $b$ si alleano,
  creando una singola squadra con i membri di entrambe.

Una sfida tra due squadre accade nel seguente modo:
- Ogni membro della prima squadra sfida ogni membro della seconda a una partita
  di _SCF_. #footnote[
    Una partita a _Sasso, Carta, Forbice_ viene giocata tra due giocatori.
    Ognuno sceglie una mossa tra sasso, carta e forbice - che in questo caso è
    la loro preferita - e la giocano. Tra sasso e carta vince carta, tra carta e
    forbice vince forbice, tra forbice e sasso vince sasso.
  ]
- Per ogni sfida, il vincitore guadagna 1 punto per la propria squadra. In caso
  di pareggio nessuna squadra guadagna punti.
- La squadra che ha ottenuto più punti vince. Se le due squadre hanno lo stesso
  punteggio la partita finisce in parità.

Aiutali a trovare i vincitori di tutte le sfide!

#implementation
Dovrai sottoporre un unico file sorgente, con estensione `.cpp` o `.py`.

#note[
  Tra gli allegati di questo problema troverai dei template #raw(task_name)`.*`
  con un esempio di implementazione.
]

Dovrai implementare le seguenti funzioni:
#signatures(
  (
    ("cpp", "void organizza(int N, string T);"),
    ("py", "def organizza(N: int, T: str) -> None:"),
  )
)
- La funzione verrà chiamata esattamente una volta all'inizio dell'esecuzione
  del tuo programma.
- L'intero $N$ rappresenta il numero di partecipanti del torneo.
- La stringa $T$, indicizzata da 0 a $N - 1$, contiene le mosse preferite dei
  partecipanti.\
  Per ogni $0 <= i < N$, $T_i$ è la mossa preferita del partecipante $i$: `'S'`,
  `'C'` o `'F'`.

#signatures(
  (
    ("cpp", "int sfida(int a, int b);"),
    ("py", "def sfida(a: int, b: int) -> int:"),
  )
)
- La funzione verrà chiamata ogni volta che due squadre si sfidano.
- L'intero $a$ rappresenta un membro della prima squadra che si sfida.
- L'intero $b$ rappresenta un membro della seconda squadra che si sfida.
- La funzione dovrà restituire il vincitore della partita: $a$, $b$ o -1 se
  finisce in pareggio.

#signatures(
  (
    ("cpp", "void allea(int a, int b);"),
    ("py", "def allea(a: int, b: int) -> None:"),
  )
)
- La funzione verrà chiamata ogni volta che due squadre si alleano.
- L'intero $a$ rappresenta un membro della prima squadra che si allea.
- L'intero $b$ rappresenta un membro della seconda squadra che si allea.

#samplegrader
Tra gli allegati di questo problema troverai una versione semplificata del
grader usato durante la valutazione, che puoi usare per testare le tue soluzioni
in locale. Il grader di esempio legge i dati da #raw(infile), chiama le funzioni
`organizza`, `sfida`, e `allea` e scrive su #raw(outfile) usando il seguente
formato.

L'input è composto da $2 + Q$ righe, contenenti:
- Riga 1: due interi separati da spazi: $N$ e $Q$.
- Riga 2: la stringa $T$.
- Riga $3 + q$ per ogni $0 <= q < Q$: la descrizione del $q$-esimo evento, che
  può essere:
  - `1 a b` se è di tipo `sfida`.
  - `2 a b` se è di tipo `allea`.

Detto $K$ il numero di chiamate alla funzione `sfida`, l'output è costituito da
$K$ righe contenenti i valori restituiti dalla funzione `sfida`.

#constraints
- $2 <= N <= constraint.MAXN$.
- $1 <= Q <= constraint.MAXQ$.
- $T_i =$ `S`, `C` o `F` per ogni $0 <= i < N$.
- $0 <= a, b < N$ per ogni chiamata a `sfida` e `allea`.
- È garantito che $a$ e $b$ non fanno parte della stessa squadra per ogni
  chiamata a `sfida` e `allea`.

#scoring
Il tuo programma verrà testato su diversi test case raggruppati in subtask. Per
ottenere il punteggio di un subtask, il tuo programma deve risolvere
correttamente tutti i test relativi ad esso.

#subtasks((
  subtask => [Casi d'esempio.],
  subtask => [Tutti i partecipanti hanno la stessa mossa preferita, formalmente
    $T_i = T_0$ per ogni $1 <= i < N$.],
  subtask => [$N <= subtask.MAXN$, $Q <= subtask.MAXQ$.],
  subtask => [$N <= subtask.MAXN$, $Q <= subtask.MAXQ$.],
  subtask => [$N <= subtask.MAXN$.],
  subtask => [Nessuna limitazione aggiuntiva.],
))

#examples(2)

#explanation
Nel *primo caso di esempio*:
1. `sfida(2, 3)`: le squadre sono `{S}` e `{C}`. Verrà fatta una singola partita
  2 e 3: tra `S` (sasso) e `C` (carta) vince carta, quindi vince 3.
2. `sfida(0, 1)`: `{F}` contro `{F}`. La sfida finisce in pareggio ($-1$).
3. `allea(3, 1)`: adesso le squadre sono: `{F}`, `{F, C}` e `{S}`.
4. `sfida(1, 2)`: `{F, C}` contro `{S}`. Si fanno due partite: `F` contro `S`
  e `C` contro `S`. Entrambe le squadre ottengono 1 punto, quindi la risposta è
  -1.
5. `sfida(0, 3)`: vince la squadra di 0.
] // statement

#editorial[
  TBD
]
