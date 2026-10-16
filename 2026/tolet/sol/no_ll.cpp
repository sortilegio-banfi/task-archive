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
    auto check = [&](int m) -> bool {
        return pfx[m] - V[m - 1] * m <= K * T;
    };

    int l = 1, r = N + 1;
    while(r - l > 1) {
        int m = (l + r) / 2;

        if(check(m)) {
            l = m;
        } else {
            r = m;
        }
    }

    int x = pfx[l] - V[l - 1] * l;

    return max({
        0,
        V[0] - T,
        V[l - 1] - (K * T - x) / l
    });
}
