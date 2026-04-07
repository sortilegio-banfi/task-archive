// @check-accepted: adjacent line
// @check-wrong-answer: examples nearly_line quadratic no_limits
#include <vector>
#include <cassert>
using namespace std;

using ll = long long;

long long atterra(int N, vector<int> U, vector<int> V) {
    vector<vector<int>> adj(N);
    for(int i = 0; i < N - 1; ++i) {
        adj[U[i]].push_back(V[i]);
        adj[V[i]].push_back(U[i]);
    }

    if(adj[0].size() == 1 && adj[N - 1].size() == 1) return -1;

    ll dist = -1;
    auto dfs = [&](int v, int f, int d, auto &&dfs) -> void {
        if(v == N - 1) dist = d;

        for(auto u: adj[v])
            if(u != f) dfs(u, v, d + 1, dfs);
    };

    dfs(0, -1, 1, dfs);

    ll ans = 0;
    if(adj[0].size() == 1 || adj[N - 1].size() == 1)
        ans = dist * (dist + 1) / 2;
    else {
        if(dist&1) ans = (dist + 1) / 2;

        dist /= 2;
        ans += dist * (dist + 1);
    }

    return ans;
}
