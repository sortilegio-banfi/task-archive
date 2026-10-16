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
    auto check = [&](int x) -> bool {
        int l = 0, r = N;
        while(r - l > 1) {
            int m = (l + r) / 2;

            if(V[m] >= x) {
                l = m;
            } else {
                r = m;
            }
        }

        return pfx[l + 1] - (ll)(l + 1) * x <= (ll)K * T;
    };

    int l = max(-1, V[0] - T - 1), r = V[0];
    while(r - l > 1) {
        int m = (l + r) / 2;

        if(check(m)) {
            r = m;
        } else {
            l = m;
        }
    }

    return r;
}
