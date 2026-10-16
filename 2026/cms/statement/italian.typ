#import "template.typ": *
#set text(lang: "it")

#statement[
La gara practice delle WEOI 2026 si è appena conclusa, quindi gli organizzatori
devono stilare la classifica finale. Sfortunatamente, si sono appena accorti che
il codice che avevano preparato per farlo è completamente rotto. Hanno bisogno
del tuo aiuto!

#figure(
  image("classifica.jpg", width: 70%),
  caption: "Lo stato attuale della classifica."
)

Devi processare un totale di $Q$ sottoposizioni, numerate da $0$ a $Q - 1$,
mandate da $N$ contestant, numerati da $0$ a $N-1$, su $M$ problemi, numerati da
$0$ a $M-1$. La sottoposizione $i$-esima è stata inviata dal contestant $C_i$
sul problema $T_i$ e ha totalizzato $S_i$ punti.

Il punteggio ottenuto dal contestant $c$ nel problema $t$ equivale al punteggio
massimo che ha mai ottenuto in una singola sottoposizione a quel problema,
oppure $0$ se non ne ha mai inviate. Il punteggio finale del contestant $c$ è
la somma di tutti i punteggi che ha ottenuto fra tutti i problemi $0 <= t < M$.

La classifica finale deve essere ordinata per punteggio totale in ordine
non-crescente. Se esistono più possibili ordinamenti, qualunque classifica fra
quelle valide verrà accettata.

Aiuta gli organizzatori a stilare la classifica!

#implementation
Dovrai sottoporre un unico file, con estensione `.cpp`.

#note[
  Tra gli allegati di questo problema troverai il template #raw(task_name
  + ".cpp") con un esempio di implementazione.
]

Dovrai implementare la seguente funzione:
#signatures((
    ("cpp", "vector<pair<int, int>> stila(int N, int M, int Q, vector<int> C,
        vector<int> T, vector<int> S);"),
))

- L'intero $N$ rappresenta il numero di contestant.
- L'intero $M$ rappresenta il numero di problemi.
- L'intero $Q$ rappresenta il numero di sottoposizioni.
- Gli array $C$, $T$, e $S$, indicizzati da $0$ a $Q-1$, descrivono le
  sottoposizioni. La sottoposizione $i$-esima è stata inviata dal contestant
  $C_i$ sul problema $T_i$ e ha totalizzato $S_i$ punti.
- La funzione dovrà restituire la classifica finale come un array $R$,
  indicizzato da $0$ a $N-1$, dove l'elemento $j$-esimo descrive il contestant
  che si è piazzato al $j$-esimo posto, tramite la coppia $("contestant"_j,
  "punteggio"_j)$.

#samplegrader
Tra gli allegati relativi a questo problema, troverai una versione semplificata
del grader usato durante la correzione, che puoi usare per testare le tue
soluzioni in locale. Il grader di esempio legge i dati da #raw(infile), chiama
la funzione `stila`, e scrive su #raw(outfile), secondo il seguente formato.

#inputformat(```
N M Q
C[0] C[1] ... C[Q-1]
T[0] T[1] ... T[Q-1]
S[0] S[1] ... S[Q-1]
```)

#outputformat(```
contestant[0] punteggio[0]
contestant[1] punteggio[1]
...
contestant[N-1] punteggio[N-1]
```)

Dove $("contestant"_j, "punteggio"_j) = R_j$, e $R$ è l'array ritornato dalla
funzione `stila`.

#constraints
- $1 <= N <= constraint.MAXN$.
- $1 <= M <= constraint.MAXM$.
- $N dot M <= constraint.MAXNM$.
- $0 <= Q <= constraint.MAXQ$.
- $0 <= C_i < N$ per ogni $0 <= i < Q$.
- $0 <= T_i < M$ per ogni $0 <= i < Q$.
- $0 <= S_i <= 100$ per ogni $0 <= i < Q$.
- Tutti i valori in input sono interi.


#scoring
Il tuo programma verrà testato su diversi casi di test raggruppati in subtask.
Per ottenere il punteggio relativo ad un subtask, è necessario risolvere
correttamente tutti i test che lo compongono.

#subtasks((
  subtask => [Esempi.],
  subtask => [Ogni coppia $(C_i, T_i)$ è diversa dalle altre e $S_i = 100$ per
    ogni $0 <= i < Q$.],
  subtask => [I punteggi ottenuti da uno stesso contestant sullo stesso problema
    sono non-decrescenti.],
  subtask => [$N dot M <= subtask.MAXNM$ e $Q <= subtask.MAXQ$.],
  subtask => [$N <= subtask.MAXN$.],
  subtask => [Nessuna limitazione aggiuntiva.],
))

#examples()

#explanation

In entrambi gli esempi ci sono due contestant. Il contestant $0$ è Marco e il
contestant $1$ è Nicholas.

Nel *primo caso di esempio*, ci sono $N = 2$ contestant, $M = 3$ problemi, e
$Q = 7$ sottoposizioni. La classifica finale è la seguente.

#figure(
  table(
    columns: 6,
    align: center,
    stroke: 0.1pt + black,
    fill: (x, y) => { if y == 0 { luma(240) } else { luma(250) } },

    table.header(
      [*Posizione*], [*Contestant*], [*Problema 0*], [*Problema 1*],
      [*Problema 2*], [*Punteggio*]
    ),

    [0], [Marco],    [100], [100], [100], [300],
    [1], [Nicholas], [73],  [100], [0],   [173],
  )
)

Nel *secondo caso di esempio*, $N = 2$, $M = 2$, e $Q = 3$. La classifica finale
è la seguente.

#figure(
  table(
    columns: 5,
    align: center,
    stroke: 0.1pt + black,
    fill: (x, y) => { if y == 0 { luma(240) } else { luma(250) } },

    table.header(
      [*Posizione*], [*Contestant*], [*Problema 0*], [*Problema 1*],
      [*Punteggio*]
    ),

    [0], [Nicholas], [100], [100], [200],
    [1], [Marco],    [0],   [100], [100],
  )
)

] //statement
