#include <vector>
#include <iostream>

using namespace std;

vector<pair<int, int>> stila(int N, int M, int Q, vector<int> C,
        vector<int> T, vector<int> S) {
    vector<pair<int, int>> R(N);

    vector<vector<int>> tabella(N, vector<int>(M, 0));
    vector<int> punteggi(N, 0);


    for(int i=0; i<Q; i++)
    {
        int score=S[i], contestant=C[i], esercizio=T[i], differenza=0;
        if(tabella[contestant][esercizio]<score)
        {
            differenza=score-tabella[contestant][esercizio];
            tabella[contestant][esercizio]=score;
            punteggi[contestant]+=differenza;
        }
    }


    for(int i=0; i<N; i++)
    {
        R[i]={i, punteggi[i]};
    }

    if(R[0].second<R[1].second)
    {
        swap(R[0], R[1]);
    }

    return R;
}

// SAMPLE GRADER, DO NOT MODIFY

#ifndef EVAL

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int N, M, Q; cin >> N >> M >> Q;

    vector<int> C(Q), T(Q), S(Q);
    for(auto &x: C) cin >> x;
    for(auto &x: T) cin >> x;
    for(auto &x: S) cin >> x;

    auto R = stila(N, M, Q, C, T, S);

    for(auto [c, x]: R) {
        cout << c << " " << x << "\n";
    }
}

#endif /* EVAL */
