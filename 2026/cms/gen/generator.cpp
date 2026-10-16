#include <queue>
#include <random>
#include <cassert>
#include <iostream>
#include <algorithm>

using namespace std;

using ll = long long;
using fl = float;

mt19937 rng;

ll wrand(ll n, ll k) {
    fl x = uniform_real_distribution<fl>(0, 1)(rng);

    ll val;
    if(k >= 0) {
        val = fl(n) * fl(pow(x, fl(1) / fl(k + 1)));
    } else {
        val = fl(n) * (fl(1) - fl(pow(x, fl(1) / fl(1 - k))));
    }

    return min(val, n - 1);
}

ll wrand(ll l, ll r, ll k) {
    return l + wrand(r - l, k);
}

void gen_first_try(int N, int M, int &Q, vector<int> &C, vector<int> &P,
        vector<int> &X, int ZEROES, const vector<int> &perm) {
    Q = min(Q, (N - ZEROES) * M);

    C.resize(Q);
    P.resize(Q);
    X.resize(Q);

    priority_queue<tuple<int, int, int>> q;

    for(int i = 0; i < N - ZEROES; ++i) {
        for(int j = 0; j < M; ++j) {
            q.emplace(rng(), perm[i], j);
        }
    }

    for(int i = 0; i < Q; ++i) {
        auto [pri, c, p] = q.top();
        q.pop();

        C[i] = c;
        P[i] = p;
        X[i] = 100;
    }
}

int main(int argc, char **argv) {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    assert(argc == 9);

    const    int           N = atoi(argv[1]);
    const    int           M = atoi(argv[2]);
             int           Q = atoi(argv[3]);
    const    int CHOICE_BIAS = atoi(argv[4]);
    const    int  VALUE_BIAS = atoi(argv[5]);
    const    int      ZEROES = atoi(argv[6]);
    const string        FLAG = argv[7];
    const    int        SEED = atoi(argv[8]);

    /*
     *           N: number of contestants.
     *           M: numbers of tasks.
     *           Q: number of submissions (may be modified).
     * CHOICE_BIAS: bias towards choosing to either increment or decrement.
     *  VALUE_BIAS: bias towards choosing the incremented value.
     *      ZEROES: number of people that don't appear in submissions.
     *        FLAG: subtask flag.
     *        SEED: random generator seed: the test number.
     *
     */

    assert(ZEROES < N);

    rng.seed(SEED);

    vector<int> perm(N);
    iota(perm.begin(), perm.end(), 0);
    shuffle(perm.begin(), perm.end(), rng);

    vector<int> C(Q), P(Q), X(Q);
    if(FLAG == "first_try") {
        gen_first_try(N, M, Q, C, P, X, ZEROES, perm);
    } else {
        uniform_int_distribution<int> dist_c(0, N - 1 - ZEROES);
        uniform_int_distribution<int> dist_p(0, M - 1);

        vector S(N, vector<int>(M));
        for(int i = 0; i < Q; ++i) {
            C[i] = perm[dist_c(rng)];
            P[i] = dist_p(rng);

            bool decrease = 0;
            if(FLAG != "non_decreasing") {
                int n = wrand(0, 101, CHOICE_BIAS);

                decrease = n < S[C[i]][P[i]];
            }

            if(decrease) {
                X[i] = wrand(0, S[C[i]][P[i]], 0);
            } else {
                X[i] = wrand(S[C[i]][P[i]], 101, VALUE_BIAS);
                S[C[i]][P[i]] = X[i];
            }
        }
    }

    cout << N << " " << M << " " << Q << "\n";

    for(int i = 0; i < Q; ++i) {
        cout << C[i] << " \n"[i == Q - 1];
    }

    for(int i = 0; i < Q; ++i) {
        cout << P[i] << " \n"[i == Q - 1];
    }

    for(int i = 0; i < Q; ++i) {
        cout << X[i] << " \n"[i == Q - 1];
    }
}
