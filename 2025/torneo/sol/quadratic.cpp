// @check-accepted: examples cubic quadratic
// @check-time-limit-exceeded: quadratic_fast_queries
// @check-runtime-error: draw
// @check-zero: no_limits
#include <string>
#include <vector>

#include <cassert>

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

    ll S_u = 0, C_u = 0, F_u = 0;
    for(auto x: teams[u]) {
        if(T[x] == 'S') S_u++;
        if(T[x] == 'C') C_u++;
        if(T[x] == 'F') F_u++;
    }

    ll S_v = 0, C_v = 0, F_v = 0;
    for(auto x: teams[v]) {
        if(T[x] == 'S') S_v++;
        if(T[x] == 'C') C_v++;
        if(T[x] == 'F') F_v++;
    }

    ll ans = 0;
    ans += S_u * F_v;
    ans += C_u * S_v;
    ans += F_u * C_v;

    ans -= S_v * F_u;
    ans -= C_v * S_u;
    ans -= F_v * C_u;

    if(ans == 0) return -1;

    return ans > 0 ? a : b;
}

void allea(int a, int b) {
    int u = lead[a];
    int v = lead[b];

    //teams.reserve(teams[u].size() + teams[v].size());

    for(auto x: teams[v]) {
        teams[u].push_back(x);
        lead[x] = u;
    }

    teams[v].clear();
    //teams[v].shrink_to_fit();
}
