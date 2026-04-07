// @check-accepted: examples adjacent quadratic
// @check-time-limit-exceeded: line nearly_line no_limits
#include <vector>
#include <array>
#include <queue>
using namespace std;

using ll = long long;

long long atterra(int N, vector<int> U, vector<int> V) {
    vector<vector<int>> adj(N);
    for(int i = 0; i < N - 1; ++i) {
        adj[U[i]].push_back(V[i]);
        adj[V[i]].push_back(U[i]);
    }

    vector<int> path;

    auto dfs = [&](int v, int f, auto &&dfs) -> bool {
        bool b = v == N - 1;

        for(auto u: adj[v]) {
            if(b) break;
            if(u == f) continue;

            b |= dfs(u, v, dfs);
        }

        if(b) path.push_back(v);

        return b;
    };

    dfs(0, -1, dfs);

    if(path.size() == N) return -1;

    vector<bool> is_path(N);
    for(auto x: path) is_path[x] = 1;

    vector<bool> vis(N);
    vector<ll> dist(N, -1);
    for(auto src: path) {
        queue<array<int, 2>> q;
        fill(vis.begin(), vis.end(), 0);

        q.push({src, 0});

        while(!q.empty()) {
            auto [v, d] = q.front(); q.pop();

            if(!is_path[v]) {
                dist[src] = d;
                break;
            }

            for(auto u: adj[v]) {
                if(vis[u]) continue;

                vis[u] = 1;
                q.push({u, d + 1});
            }
        }
    }

    ll ans = 0;
    for(auto x: path)
        ans += dist[x];

    return ans;
}
