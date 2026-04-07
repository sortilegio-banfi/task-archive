// @check-accepted: examples line nearly_line quadratic
// @check-time-limit-exceeded: adjacent no_limits
#include <vector>
#include <queue>
#include <array>
#include <climits>
using namespace std;

using ll = long long;

long long atterra(int N, vector<int> U, vector<int> V) {
    vector<vector<int>> adj(N);
    for(int i = 0; i < N - 1; ++i) {
        adj[U[i]].push_back(V[i]);
        adj[V[i]].push_back(U[i]);
    }

    vector<int> sources;
    vector<int> path;

    auto dfs = [&](int v, int f, auto &&dfs) -> bool {
        bool b = v == N - 1;

        for(auto u: adj[v]) {
            if(b) break;
            if(u == f) continue;

            b |= dfs(u, v, dfs);
        }

        if(!b) return 0;

        for(auto u: adj[v]) {
            if(u == f) continue;
            if(!path.empty() && u == path.back()) continue;

            sources.push_back(u);
        }

        path.push_back(v);

        return 1;
    };

    dfs(0, -1, dfs);

    if(path.size() == N) return -1;

    vector<bool> vis(N);
    vector<ll> dist(N, LLONG_MAX);
    for(auto src: sources) {
        queue<array<int, 2>> q;
        fill(vis.begin(), vis.end(), 0);

        q.push({src, 0});

        while(!q.empty()) {
            auto [v, d] = q.front(); q.pop();

            dist[v] = min(dist[v], (ll)d);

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
