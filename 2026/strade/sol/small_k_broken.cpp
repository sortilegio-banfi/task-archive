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

    queue<int> q0, q1;
    q0.emplace(0);

    while(!q0.empty()) {
        int v = q0.front();
        q0.pop();

        for(int u: G[v]) {
            if(vis[u]) continue;
            vis[u] = 1;
            q0.emplace(u);
        }

        for(int u: rG[v]) {
            q1.emplace(u);
        }
    }

    if(vis[N-1]) return 0;
    if(K == 0) return -1;

    while(!q1.empty()) {
        int v = q1.front();
        q1.pop();

        for(int u: G[v]) {
            if(vis[u]) continue;
            vis[u] = 1;
            q1.emplace(u);
        }
    }

    if(vis[N-1]) return 1;
    return -1;
}
