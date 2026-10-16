#include <vector>

using namespace std;

constexpr int ROOT = 368;

int desospettisciti(int N, int M, int K, vector<int> A, vector<int> B) {
    vector<vector<int>> adj(N), radj(N);
    for(int e = 0; e < M; ++e) {
        adj[A[e]].emplace_back(B[e]);
        radj[B[e]].emplace_back(A[e]);
    }

    vector d(N, vector<int>(ROOT, K + 1));
    vector<vector<pair<int, int>>> q(ROOT);

    d[0][0] = 0;
    q[0].emplace_back(0, 0);

    int cnt = 1;
    for(int l = 0; cnt > 0; ++l) {
        const int m = l % ROOT;
        for(int p = 0; p < q[m].size(); ++p) {
            auto [u, k] = q[m][p];

            if(d[u][k] < l) continue;
            if(u == N - 1) return l;

            for(auto v: adj[u]) {
                if(l < d[v][0]) {
                    cnt += 1;
                    d[v][0] = l;
                    q[m].emplace_back(v, 0);
                }
            }

            if(k++ >= ROOT) continue;

            for(auto v: radj[u]) {
                if(l + k < d[v][k]) {
                    cnt += 1;
                    d[v][k] = l + k;
                    q[(m + k) % ROOT].emplace_back(v, k);
                }
            }
        }

        cnt -= q[m].size();
        q[m].clear();
    }

    return -1;
}
