#include <queue>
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
    priority_queue<
        tuple<int, int, int>,
        vector<tuple<int, int, int>>,
        greater<tuple<int, int, int>>
    > q;

    d[0][0] = 0;
    q.emplace(0, 0, 0);

    while(!q.empty()) {
        auto [l, u, k] = q.top();
        q.pop();

        if(d[u][k] < l) continue;
        if(u == N - 1) return l;

        for(auto v: adj[u]) {
            if(l < d[v][0]) {
                d[v][0] = l;
                q.emplace(l, v, 0);
            }
        }

        if(k++ >= ROOT) continue;

        l += k;

        for(auto v: radj[u]) {
            if(l < d[v][k]) {
                d[v][k] = l;
                q.emplace(l, v, k);
            }
        }
    }

    return -1;
}
