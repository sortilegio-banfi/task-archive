#include <random>
#include <cassert>
#include <iostream>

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

int main(int argc, char **argv) {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    assert(argc == 11);

    const int       N = atoi(argv[1]);
    const int       Q = atoi(argv[2]);
    const int   P_MAX = atoi(argv[3]);
    const int  P_BASE = atoi(argv[4]);
    const int P_DELTA = atoi(argv[5]);
    const int   K_MAX = min(atoi(argv[6]), N);
    const int  K_BIAS = atoi(argv[7]);
    const int   T_MAX = atoi(argv[8]);
    const int  T_BIAS = atoi(argv[9]);
    const int    SEED = atoi(argv[10]);

    /*
     *       N: number of planes.
     *       Q: number of scenarios.
     *   P_MAX: maximum smell.
     *  P_BASE: see P_DELTA.
     * P_DELTA: smells will be generated in [P_BASE +- P_DELTA].
     *   K_MAX: maximum value of K.
     *  K_BIAS: bias towards choosing K.
     *   T_MAX: maximum value of T.
     *  T_BIAS: bias towards choosing T.
     *    SEED: random generator seed: the test number.
     *
     */

    rng.seed(SEED);

    vector<int> P(N), K(Q), T(Q);
    for(int i = 0; i < N; ++i) {
        const int lo = max(0, P_BASE - P_DELTA);
        const int hi = min(P_MAX, P_BASE + P_DELTA) + 1;

        P[i] = wrand(lo, hi, 0);
    }

    for(int j = 0; j < Q; ++j) {
        K[j] = wrand(0, K_MAX + 1, K_BIAS);
        T[j] = wrand(0, T_MAX + 1, T_BIAS);
    }

    cout << N << " " << Q << "\n";

    for(int i = 0; i < N; ++i) {
        cout << P[i] << " \n"[i == N - 1];
    }

    for(int j = 0; j < Q; ++j) {
        cout << K[j] << " " << T[j] << "\n";
    }
}
