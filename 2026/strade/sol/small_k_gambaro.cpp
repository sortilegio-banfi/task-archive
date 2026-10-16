#include <vector>
#include <queue>
using namespace std;

int desospettisciti(int N, int M, int K, vector<int> A, vector<int> B) {
    vector<vector<int>> G(N), rG(N);

    for(int i=0; i<M; i++) {
        G[A[i]].push_back(B[i]);
        rG[B[i]].push_back(A[i]);
    }

    vector<bool> vis(N);
    vis[0] = 1;

    queue<int> q;
    q.emplace(0);

    auto bfs = [&]() -> void {
        while(!q.empty()) {
            int v = q.front();
            q.pop();

            for(int u: G[v]) {
                if(vis[u]) continue;
                vis[u] = 1;
                q.emplace(u);
            }
        }
    };

    bfs();

    if(vis[N-1]) return 0;
    if(K == 0) return -1;

    vector<bool> add(N);

    for(int i = 0; i < N; i++) {
        if(vis[i]) {
            for(int v: rG[i])
                add[v] = 1;
        }
    }

    for(int i = 0; i < N; i++)
        if(!vis[i] && add[i]) vis[i] = 1, q.emplace(i);

    bfs();

    if(vis[N-1]) return 1;
    return -1;
}
