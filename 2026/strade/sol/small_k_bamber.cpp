#include <queue>
#include <vector>

using namespace std;

int desospettisciti(int N, int M, int K, vector<int> A, vector<int> B) {
    vector<vector<int>> adj(N), radj(N);
    for(int e = 0; e < M; ++e) {
        adj[A[e]].emplace_back(B[e]);
        radj[B[e]].emplace_back(A[e]);
    }

    vector<int> d(N, 2);
    deque<pair<int, int>> q;

    d[0] = 0;
    q.emplace_back(0, 0);

    while(!q.empty()) {
        auto [l, u] = q.front();
        q.pop_front();

        if(d[u] != l) continue;

        for(auto v: adj[u]) {
            if(d[u] < d[v]) {
                d[v] = d[u];
                q.emplace_front(d[v], v);
            }
        }

        for(auto v: radj[u]) {
            if(d[u] + 1 < d[v]) {
                d[v] = d[u] + 1;
                q.emplace_back(d[v], v);
            }
        }
    }

    return d[N - 1] <= K ? d[N - 1] : -1;
}
