// @check-accepted: examples cubic quadratic quadratic_fast_queries
// @check-runtime-error: draw no_limits
#include <string>
#include <vector>
using namespace std;

using ll = long long;

string T;

vector<vector<int>> teams;
vector<int> lead;

vector<ll> S, C, F;

void organizza(int N, string T) {
    ::T = T;

    teams.resize(N);
    lead.resize(N);

    for(int i = 0; i < N; ++i) {
        teams[i].push_back(i);
        lead[i] = i;
    }

    S.resize(N, 0);
    C.resize(N, 0);
    F.resize(N, 0);
    for(int i = 0; i < N; ++i)
        (T[i] == 'S' ? S[i] : (T[i] == 'C' ? C[i] : F[i]))++;

}

int sfida(int a, int b) {
    int u = lead[a];
    int v = lead[b];

    ll ans = 0;
    ans += S[u] * F[v];
    ans += C[u] * S[v];
    ans += F[u] * C[v];

    ans -= S[v] * F[u];
    ans -= C[v] * S[u];
    ans -= F[v] * C[u];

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

    S[u] += S[v];
    C[u] += C[v];
    F[u] += F[v];

    teams[v].clear();
    //teams[v].shrink_to_fit();
}
