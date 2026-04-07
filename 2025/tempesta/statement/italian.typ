#import "template.typ": *
#set text(lang: "it")

#statement[
Finita la gita in Romania, Matteo e Nicholas prendono un volo per tornare in
Italia. Tuttavia quando il loro aereo sta per passare sopra il suolo italiano
notano che c'è un enorme tempesta!

Lo spazio aereo italiano può essere rappresentato come una rete di $N$ aeroporti
connessi da $N-1$ passaggi bidirezionali. Esiste almeno una sequenza di
passaggi che permette di raggiungere qualsiasi aeroporto partendo da qualsiasi
altro aeroporto nella rete.

Il primo aeroporto che sorvoleranno sarà l'aeroporto 0. La loro destinazione è
l'aeroporto $N-1$ (l'aeroporto di Bergamo).

#figure(
  image("verona.jpg", width: 70%),
  caption: [L'aeroporto _Il Caravaggio_ di Bergamo.],
)

Sopra ogni aeroporto la tempesta ha un'intensità che inizialmente è pari a 1. Il
loro aereo può sorvolare soltanto aeroporti senza tempesta (quindi con intesità
pari a 0) e può muoversi solo attraverso i passaggi che li collegano.

Fortunatamente, hanno dei contatti divini in grado di spostare la tempesta da un
aeroporto verso altri aeroporti adiacenti
#footnote[Due aeroporti sono adiacenti se e solo se esiste un passaggio che li
  collega direttamente.]<fn>.
Se spostano la tempesta dall'aeroporto $u$ all'aeroporto $v$
(che hanno intensità $I_u$ e $I_v$):
- Devono aspettare $I_u$ minuti che si sposti la tempesta.
- L'intensità $I_v$ incrementa di $I_u$.
- L'intensità $I_u$ diventa 0.

Possono iniziare a spostare una tempesta se e solo se non ne stanno già
spostando un'altra. Inoltre tutti gli spostamenti accadono prima che l'aereo
entri nello spazio aereo italiano.

Aiutali a trovare la minima attesa che serve per ottenere un percorso senza
tempesta dall'aeroporto 0 all'aeroporto $N-1$, o determina che ciò non è
possibile!

#implementation
Dovrai sottoporre un unico file sorgente, con estensione `.cpp` o `.py`.

#note[
  Tra gli allegati di questo problema troverai dei template #raw(task_name)`.*`
  con un esempio di implementazione.
]

Dovrai implementare la seguente funzione:
#signatures(
  (
    ("cpp", "long long atterra(int N, vector<int> U, vector<int> V);"),
    ("py", "def atterra(N: int, U: list[int], V: list[int]) -> int:"),
  )
)
- L'intero $N$ rappresenta il numero di aeroporti.
- Gli array $U$ e $V$ rappresentano gli $N-1$ passaggi, in particolare c'è un
  passaggio tra gli aeroporti $U_i$ e $V_i$ per ogni $0 <= i < N-1$.
- La funzione dovrà restituire la minima attesa che possono ottenere, o -1 se
  non è possibile atterrare a Bergamo.

#samplegrader
Tra gli allegati di questo problema troverai una versione semplificata del
grader usato durante la valutazione, che puoi usare per testare le tue soluzioni
in locale. Il grader di esempio legge i dati da #raw(infile), chiama la funzione
`atterra` e scrive su #raw(outfile) usando il seguente formato.

L'input è composto da $N$ righe, contenenti:
- Riga 1: l'intero $N$.
- Riga 2 + $i$ $(0 <= i < N-1)$: i due interi $U_i$ e $V_i$.

L’output è costituito da una singola riga contenente il valore restituito dalla
funzione `atterra`.

#constraints
- $2 <= N <= constraint.MAXN$.
- $0 <= U_i, V_i < N$ per ogni $0 <= i < N-1$.

#scoring
Il tuo programma verrà testato su diversi test case raggruppati in subtask. Per
ottenere il punteggio di un subtask, il tuo programma deve risolvere
correttamente tutti i test relativi ad esso.

#subtasks((
  subtask => [Casi d'esempio.],
  subtask => [Gli aeroporti 0 e $N-1$ sono adiacenti@fn.],
  subtask => [La rete di aeroporti è una linea, quindi ogni aeroporto è
    adiacente@fn ad al massimo altri 2 aeroporti.],
  subtask => [Il minimo numero di passaggi da attraversare per andare
    dall'aeroporto 0 all'aeroporto $N-1$ è $N-2$.],
  subtask => [$N <= subtask.MAXN$.],
  subtask => [Nessuna limitazione aggiuntiva.],
))

#examples(2)

#explanation
Nel *primo caso di esempio*, abbiamo la seguente situazione:
#figure(
  image("figures/sample0.svg", width: 50%),
)

Le intensità iniziali sono: $I = \{1, 1, 1, 1, 1\}$.

Consideriamo il percorso $0 -> 1 -> 3 -> 4$.

Affinché l'aereo possa passarci, ognuno degli aeroporti nel percorso deve avere
tempesta di intensità pari a 0.

Possiamo spostare la tempesta nel seguente modo:
1. $0 -> 1$, aspettano 1 minuto. $I = \{0, 2, 1, 1, 1\}$.
2. $4 -> 3$, aspettano 1 minuto. $I = \{0, 2, 1, 2, 0\}$.
3. $3 -> 1$, aspettano 2 minuti. $I = \{0, 4, 1, 0, 0\}$.
4. $1 -> 2$, aspettano 4 minuti. $I = \{0, 0, 5, 0, 0\}$.

Nel *secondo caso di esempio*, abbiamo la seguente situazione:
#figure(
  image("figures/sample1.svg", width: 50%),
)

Le intensità iniziali sono: $I = \{1, 1, 1\}$.

In questo caso non è possibile ottenere un percorso libero tra 0 e $N-1$. Il
loro aereo dovrà essere dirottato.

] //statement

#editorial[
  TBD
]
