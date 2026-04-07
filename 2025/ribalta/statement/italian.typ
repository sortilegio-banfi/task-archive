#import "template.typ": *
#set text(lang: "it")

#statement[
Dopo aver vinto il fantastico torneo di _Sasso, Carta, Forbice_, Matteo e
Nicholas partecipano alla terza edizione de _I Giochi Olimpici ACTS_, in
particolare gli interessa l'evento _Ribalta_.

L'evento consiste nel ribaltare $N$ materassini - alcuni rivolti verso l’alto,
altri verso il basso - senza usare le mani, mentre l’intera squadra di sette
persone si trova sopra di essi.

#figure(
  image("medaglia.jpg", width: 70%),
  caption: "La medaglia data ai vincitori dei Giochi."
)

Lo scopo è di ottenere il massimo numero di materassini rivolti verso l'alto.
Tuttavia in ogni momento può essere ribaltato solo il materassino più a sinistra
che non è già stato ribaltato.

Formalmente, per ribaltare il materassino $i$ $(0 < i < N)$ bisogna aver
ribaltato ogni materassino $j$ $(0 <= j < i)$. All'inizio si può ribaltare solo
il materassino 0.

Aiutali a trovare il massimo numero di materassini rivolti verso l'alto che
possono ottenere!

#implementation
Dovrai sottoporre un unico file sorgente, con estensione `.cpp` o `.py`.

#note[
  Tra gli allegati di questo problema troverai dei template #raw(task_name)`.*`
  con un esempio di implementazione.
]

Dovrai implementare la seguente funzione:
#signatures(
  (
    ("cpp", "int ribalta(int N, string S);"),
    ("py", "def ribalta(N: int, S: str) -> int:"),
  )
)
- L'intero $N$ rappresenta il numero di materassini.
- La stringa $S$, indicizzata da 0 a $N-1$, contiene lo stato iniziale dei
  materassini: `'0'` se sono rivolti verso il basso o `'1'` se sono rivolti
  verso l'alto.
- La funzione dovrà restituire il massimo numero di materassini rivolti
    verso l'alto che possono ottenere.

#samplegrader
Tra gli allegati di questo problema troverai una versione semplificata del
grader usato durante la valutazione, che puoi usare per testare le tue soluzioni
in locale. Il grader di esempio legge i dati da #raw(infile), chiama la funzione
`ribalta` e scrive su #raw(outfile) usando il seguente formato.

L'input è composto da due righe, contenenti:
- Riga 1: l'intero $N$.
- Riga 2: la stringa $S$.

L’output è costituito da una singola riga contenente il valore restituito dalla
funzione `ribalta`.

#constraints
- $1 <= N <= constraint.MAXN$.
- $S_i =$ `'0'` o `'1'` per ogni $0 <= i < N$.

#scoring
Il tuo programma verrà testato su diversi test case raggruppati in subtask. Per
ottenere il punteggio di un subtask, il tuo programma deve risolvere
correttamente tutti i test relativi ad esso.

#subtasks((
  subtask => [Casi d'esempio.],
  subtask => [Tutti i materassini sono rivolti dallo stesso lato, formalmente
    $S_i = S_0$ per ogni $1 <= i < N$.],
  subtask => [$N <= subtask.MAXN$.],
  subtask => [Nessuna limitazione aggiuntiva.],
))

#examples(2)

#explanation
Nel *primo caso di esempio*, è ottimale non fare niente, quindi la risposta è il
numero di materassini rivolti verso l'alto nella configurazione originale.

Nel *secondo caso di esempio*, è ottimale ribaltare tutti i materassini tranne
l'ultimo.
] //statement

#editorial[
  TBD
]
