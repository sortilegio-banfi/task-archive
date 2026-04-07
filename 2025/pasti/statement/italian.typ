#import "template.typ": *
#set text(lang: "it")

#statement[
Dopo essersi associati all'_Associazione per Cantanti Tenori Sardi (ACTS)_,
Matteo e Nicholas si incontrano all'aeroporto di Bergamo per andare alla sede in
Romania.

Per compensare un ritardo di tre ore causato da un guasto, la compagnia aerea
decide di dare a tutti i passeggeri del volo un buono di 5€ da spendere in
pasti. _Wow!_

#figure(
  image("denti_bionici.jpg", width: 70%),
  caption: "Il capo dell'associazione."
)

Con i due buoni comprano $N$ piatti - l'$i$-esimo dei quali
ha una bontà $V_i$ - che vogliono dividere in due pasti in modo equo.

Decidono che una divisione è ottima se:
1. Ogni piatto è in esattamente uno dei due pasti.
2. La differenza tra le bontà dei due pasti è minima.

La bontà di un pasto è definita come la somma delle bontà dei piatti del pasto.

Aiutali a trovare la differenza delle bontà dei pasti in una qualsiasi divisione
ottima!

#implementation
Dovrai sottoporre un unico file sorgente, con estensione `.cpp` o `.py`.

#note[
  Tra gli allegati di questo problema troverai dei template #raw(task_name)`.*`
  con un esempio di implementazione.
]

Dovrai implementare la seguente funzione:
#signatures(
  (
    ("cpp", "int dividi(int N, vector<int> V);"),
    ("py", "def dividi(N: int, V: list[int]) -> int:"),
  )
)

- L'intero $N$ rappresenta il numero di piatti.
- L'array $V$, indicizzato da $0$ a $N-1$, contiene le bontà dei piatti.
- La funzione deve restituire la minima differenza di bontà che si può ottenere.

#samplegrader
Tra gli allegati di questo problema troverai una versione semplificata del
grader usato durante la valutazione, che puoi usare per testare le tue soluzioni
in locale. Il grader di esempio legge i dati da #raw(infile), chiama la funzione
`dividi` e scrive su #raw(outfile) usando il seguente formato.

L'input è composto da due righe, contenenti:
- Riga 1: l'intero $N$.
- Riga 2: $N$ interi separati da spazi: gli elementi $V_0,V_1,...,V_(N-1)$.

L’output è costituito da una singola riga contenente il valore restituito dalla
funzione `dividi`.

#constraints
- $2 <= N <= constraint.MAXN$.
- $1 <= V_i <= constraint.MAXV$ per ogni $0 <= i < N$.
- La somma delle bontà dei piatti non supera $constraint.MAXSUM$.

#scoring
Il tuo programma verrà testato su diversi test case raggruppati in subtask. Per
ottenere il punteggio di un subtask, il tuo programma deve risolvere
correttamente tutti i test relativi ad esso.

#subtasks((
  subtask => [Casi d'esempio.],
  subtask => [Tutti i piatti hanno la stessa bontà, formalmente $V_i = V_0$ per
    ogni $1 <= i < N$.],
  subtask => [$N <= subtask.MAXN$.],
  subtask => [Nessuna limitazione aggiuntiva.],
))

#examples(3)

#explanation
Siano $A$ e $B$ rispettivamente i pasti di Matteo e Nicholas:

Nel *primo caso di esempio*, una divisione ottima è $A = {1, 3}$ e $B = {4}$. In
questa divisione entrambi i pasti hanno una bontà di 4, quindi la risposta è 0.

Nel *secondo caso di esempio*, una divisione ottima è $A = {1, 2, 5}$ e
$B = {3, 4}$.

Nel *terzo caso di esempio*, una divisione ottima è $A = {2, 3, 4}$ e $B = {7}$.
] //statement

#editorial[
  TBD
]
