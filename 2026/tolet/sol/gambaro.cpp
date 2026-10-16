#include <algorithm>
#include <vector>
using ll = long long;
using namespace std;

vector<ll> pfx;
vector<int> V;

void acquista(int N, vector<int> P) {
    V.swap(P);
    sort(V.rbegin(), V.rend());

    pfx.resize(N+1);
    V.push_back(0);

    for(int i=1; i<=N; i++) {
        pfx[i] = pfx[i-1] + (ll)(V[i-1] - V[i])*i;
    }
}

int ispeziona(int K, int T) {
    ll w = (ll)K*T;

    int q = upper_bound(pfx.begin(), pfx.end(), w)-pfx.begin();
    return max({0LL, (ll)V[0]-T, V[q-1] - (w - pfx[q-1])/q});
}
