#include <bits/stdc++.h>
using namespace std;

struct player
{
    int id;
    int score=0;
};

bool operator<(const player &a, const player &b)
{
    return a.score>b.score;
}

vector<pair<int, int>> stila(int N, int M, int Q, vector<int> C,
        vector<int> T, vector<int> S) {
    vector<pair<int, int>> R(N);

    vector<vector<int>> tabella(N, vector<int>(M, 0));
    vector<player> punteggi(N, {0, 0});


    for(int i=0; i<Q; i++)
    {
        int score=S[i], contestant=C[i], esercizio=T[i], differenza=0;
        if(tabella[contestant][esercizio]<score)
        {
            differenza=score-tabella[contestant][esercizio];
            tabella[contestant][esercizio]=score;
            punteggi[contestant].score+=differenza;
            punteggi[contestant].id=contestant;
        }
    }

    sort(punteggi.begin(), punteggi.end());

    for(int i=0; i<N; i++)
    {
        R[i]={punteggi[i].id, punteggi[i].score};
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
