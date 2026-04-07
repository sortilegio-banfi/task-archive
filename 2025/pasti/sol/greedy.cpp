// @check-accepted: same_weight
// @check-wrong-answer: examples exponential no_limits
#include <vector>
#include <algorithm>
using namespace std;

int dividi(int N, vector<int> V) {
    if(N == 2) return abs(V[0] - V[1]);

    sort(V.begin(), V.end());

    int ans = 0;
    for(int i = 0; i < N / 2; ++i) {
        int k = 2 * (int)(i % 2 == 0) - 1;

        ans += (V[i] + V[N - i - 1]) * k;
    }

    if(N&1) ans += ans < 0 ? V[N/2] : -V[N/2];

    return abs(ans);
}
