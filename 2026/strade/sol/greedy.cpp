#include <queue>
#include <vector>

using namespace std;

int desospettisciti(int N, int M, int K, vector<int> A, vector<int> B) {
    vector<vector<int>> adj(N), radj(N);
    for(int e = 0; e < M; ++e) {
        adj[A[e]].emplace_back(B[e]);
        radj[B[e]].emplace_back(A[e]);
    }

    vector d(N, K + 1);

    priority_queue<
        tuple<int, int, int>,
        vector<tuple<int, int, int>>,
        greater<tuple<int, int, int>>
    > q;

    d[0] = 0;
    q.emplace(0, 0, 0);

    while(!q.empty()) {
        auto [l, k, u] = q.top();
        q.pop();

        if(d[u] != l) continue;
        if(u == N - 1) return l;

        for(auto v: adj[u]) {
            if(l + k + 1 < d[v]) {
                d[v] = l + k + 1;
                q.emplace(d[v], k + 1, v);
            }
        }
    }

    return -1;
}
