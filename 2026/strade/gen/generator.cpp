#include <random>
#include <cassert>
#include <numeric>
#include <iostream>
#include <algorithm>

#include "sol/solution.cpp"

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

void gen_line(const int N, const int M, vector<int> &A, vector<int> &B) {
    A.resize(M);
    B.resize(M);

    for(int e = 0; e < M; ++e) {
        A[e] = e;
        B[e] = e + 1;
    }
}

void gen_tree(const int N, const int M, vector<pair<int, int>> &ed,
        const int TREE_BIAS) {
    for(int i = 1; i < N; ++i) {
        ed.emplace_back(wrand(i, TREE_BIAS), i);
    }
}

int main(int argc, char **argv) {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    assert(argc == 10);

    const    int              N = atoi(argv[1]);
             int              M = atoi(argv[2]);
    const string      TREE_FLAG = argv[3];
    const    int      TREE_BIAS = atoi(argv[4]);
    const    int DIRECTION_BIAS = atoi(argv[5]);
    const string         K_FLAG = argv[6];
    const    int          K_MAX = atoi(argv[7]);
    const    int        K_DELTA = atoi(argv[8]);
    const    int           SEED = atoi(argv[9]);

    /*
     *              N: number of nodes.
     *              M: number of edges (may be modified).
     *      TREE_FLAG: base tree type: "NONE", "TREE", or "LINE" (subtask).
     *      TREE_BIAS: tree parent bias [star, line].
     * DIRECTION_BIAS: edge direction bias [forwards, backwards].
     *         K_FLAG: K generation flag: "YES", "NO", "MAYBE".
     *          K_MAX: maximum possible value of K.
     *        K_DELTA: see K generation table.
     *           SEED: random generator seed: the test number.
     *
     * ----- K generation -----
     *  1. Graph is not connected: [max(0, K_MAX - K_DELTA), K_MAX].
     *  2. Graph is connected (based on K_FLAG):
     *    -   "YES": [max(answer, K_MAX - K_DELTA), K_MAX].
     *    -    "NO": [max(0, answer - K_DELTA), answer).
     *    - "MAYBE": [max(0, answer - K_DELTA), min(K_MAX, answer + K_DELTA)].
     *
     */

    rng.seed(SEED);

    vector<int> A(M), B(M);
    if(TREE_FLAG == "LINE") {
        M = N - 1;
        gen_line(N, M, A, B);
    } else if(TREE_FLAG == "NONE" || TREE_FLAG == "TREE") {
        vector<pair<int, int>> ed;
        ed.reserve(M);

        if(TREE_FLAG == "TREE") {
            gen_tree(N, M, ed, TREE_BIAS);

            while(ed.size() < M - 1) {
                const int u = wrand(N, 0);
                const int v = wrand(N, 0);

                ed.emplace_back(u, v);
            }

            if(ed.size() < M) {
                const int delta = wrand((int)sqrt(N), -5);

                const int u = wrand(N, 0);
                const int v = u + (wrand(2, 0) ? +delta : -delta);

                ed.emplace_back(u, v);
            }
        } else {
            const int split = wrand(N - 1, 0);

            while(ed.size() < M) {
                int lo, hi;
                if(wrand(2, 0) == 0) {
                    lo = 0, hi = split + 1;
                } else {
                    lo = split + 1, hi = N;
                }

                const int u = wrand(lo, hi, 0);
                const int v = wrand(lo, hi, 0);

                ed.emplace_back(u, v);
            }
        }

        vector<int> p(N);
        iota(p.begin(), p.end(), 0);
        shuffle(p.begin() + 1, p.end() - 1, rng);

        vector<int> q(M);
        iota(q.begin(), q.end(), 0);
        shuffle(q.begin(), q.end(), rng);

        for(int e = 0; e < M; ++e) {
            A[q[e]] = p[ed[e].first];
            B[q[e]] = p[ed[e].second];
        }
    } else {
        assert(0 && "TREE_FLAG is invalid.");
    }

    vector<vector<pair<int, int>>> adj(N);
    for(int e = 0; e < M; ++e) {
        adj[A[e]].emplace_back(B[e], e);
        adj[B[e]].emplace_back(A[e], e);
    }

    vector<int> vis(N);

    queue<int> q;
    q.emplace(0);
    vis[0] = 1;

    while(!q.empty()) {
        int u = q.front();
        q.pop();
        vis[u] = 2;

        for(auto [v, e]: adj[u]) {
            if(vis[v] == 2) continue;

            A[e] = u;
            B[e] = v;

            if(vis[v] == 0)
                q.emplace(v), vis[v] = 1;
        }
    }

    for(int e = 0; e < M; ++e) {
        if(wrand(2, DIRECTION_BIAS)) {
            swap(A[e], B[e]);
        }
    }

    int K = -1;

    const int test_answer = desospettisciti(N, M, INF, A, B);

    if(test_answer < 0) {
        K = wrand(max(0, K_MAX - K_DELTA), K_MAX);
    } else {
        if(K_FLAG == "YES") {
            K = wrand(max(test_answer, K_MAX - K_DELTA), K_MAX + 1, 0);
        } else if(K_FLAG == "NO") {
            K = wrand(max(0, test_answer - K_DELTA), test_answer, 0);
        } else if(K_FLAG == "MAYBE") {
            K = wrand(
                test_answer - K_DELTA,
                test_answer + K_DELTA,
                2
            );
        } else {
            assert(0 && "K_FLAG is invalid.");
        }
    }

    K = max(K, 0);
    K = min(K, K_MAX);

    cout << N << " " << M << " " << K << "\n";

    for(int e = 0; e < M; ++e) {
        cout << A[e] << " " << B[e] << "\n";
    }
}
