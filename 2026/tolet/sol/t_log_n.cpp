#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

int N;
vector<int> V;

void acquista(int N, vector<int> P) {
    ::N = N;
    ::V = P;

    sort(V.rbegin(), V.rend());
}

int ispeziona(int K, int T) {
    auto check = [&](int x) -> bool {
        ll s = 0;
        int i = 0;
        for(; i < N; ++i) {
            if(V[i] < x) break;
            s += V[i];
        }

        return s - (ll)i * x <= (ll)K * T;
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
