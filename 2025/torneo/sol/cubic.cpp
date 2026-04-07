// @check-accepted: examples cubic
// @check-time-limit-exceeded: draw quadratic quadratic_fast_queries no_limits
#include <string>
#include <vector>

using namespace std;

using ll = long long;

string T;

vector<vector<int>> teams;
vector<int> lead;

void organizza(int N, string T) {
    ::T = T;

    teams.resize(N);
    lead.resize(N);

    for(int i = 0; i < N; ++i) {
        teams[i].push_back(i);
        lead[i] = i;
    }
}

int sfida(int a, int b) {
    int u = lead[a];
    int v = lead[b];

    auto score = [&](char x, char y) {
        if(x == y) return 0;

        if(x == 'S' && y == 'F') return 1;
        if(x == 'C' && y == 'S') return 1;
        if(x == 'F' && y == 'C') return 1;

        return -1;
    };

    ll ans = 0;
    for(auto x: teams[u])
        for(auto y: teams[v])
            ans += score(T[x], T[y]);

    if(ans == 0) return -1;

    return ans > 0 ? a : b;
}

void allea(int a, int b) {
    int u = lead[a];
    int v = lead[b];

    for(auto x: teams[v]) {
        teams[u].push_back(x);
        lead[x] = u;
    }

    teams[v].clear();
}
