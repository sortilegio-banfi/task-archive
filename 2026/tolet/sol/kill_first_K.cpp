#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

int N;
vector<int> V;
vector<ll> pfx;

void acquista(int N, vector<int> P) {
    ::N = N;
    ::V = P;
    pfx.resize(N + 1);

    sort(V.rbegin(), V.rend());

    for(int i = 0; i < N; ++i) {
        pfx[i + 1] = pfx[i] + V[i];
    }
}

int ispeziona(int K, int T) {
    if(K == 0 || T == 0) return V[0];

    int l = K;

    ll x = pfx[l] - (ll)V[l - 1] * l;

    return (int)max({
        0LL,
        (ll)V[0] - T,
        V[l - 1] - ((ll)K * T - x) / l
    });
}
