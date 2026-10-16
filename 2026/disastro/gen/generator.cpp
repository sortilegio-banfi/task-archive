#include <random>
#include <cassert>
#include <iostream>
#include <algorithm>

using namespace std;

using ll = long long;
using fl = float;

mt19937 rng;

constexpr int INF = 1e9;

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

    assert(argc == 7);

    const    int      N = atoi(argv[1]);
    const    int      K = atoi(argv[2]);
    const    int   MAXA = atoi(argv[3]);
    const    int A_BIAS = atoi(argv[4]);
    const string   FLAG = argv[5];
    const    int   SEED = atoi(argv[6]);

    /*
     *       N: length of the array.
     *       K: number of skipped values.
     *    MAXA: maximum possible value.
     *  A_BIAS: bias to generate values with (where applicable).
     *    FLAG: test type. See table below.
     *    SEED: random generator seed: the test number.
     *
     * ----- FLAG -----
     *  - "random": fully random test.
     *  - "non_increasing": random, but the array is sorted (subtask).
     *  - "peaks": big values generated with two slightly smaller values within
     *      K - 1: (X - c) 0 ... X 0 ... (X - c), for some small constant c.
     *
     */

    rng.seed(SEED);

    vector<int> A(N);
    if(FLAG == "random" || FLAG == "non_increasing") {
        for(int i = 0; i < N; ++i) {
            A[i] = wrand(0, MAXA + 1, A_BIAS);
        }

        if(FLAG == "non_increasing") {
            sort(A.rbegin(), A.rend());
        }
    } else if(FLAG == "peaks") {
        for(int i = 0; i < N; ++i) {
            A[i] = wrand(0, MAXA + 1, -3);
        }

        for(int i = 0; i + 2 * K - 2 < N; i += 3 * K - 2 + wrand(5, 0)) {
            A[i + K - 1] = wrand(0, MAXA + 1, 5);
            A[i] = A[i + 2 * K - 2] = A[i + K - 1] - wrand(8, 1);
        }
    } else assert(0 && "Invalid FLAG parameter.");

    cout << N << " " << K << "\n";

    for(int i = 0; i < N; ++i) {
        cout << A[i] << " \n"[i == N - 1];
    }
}
