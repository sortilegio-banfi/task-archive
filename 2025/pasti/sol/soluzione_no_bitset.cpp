// @check-accepted: examples same_weight exponential no_limits
#include <vector>
using namespace std;

constexpr int MAXN = 1e5+7;

int dividi(int N, vector<int> V) {
    vector<int> kp(MAXN); kp[0] = 1;

    int sum = 0;
    for(auto x: V) {
        sum += x;

        for(int i = MAXN - 1; i >= x; i--)
            kp[i] |= kp[i - x];
    }

    int i = (sum - 1) / 2 + 1;
    for(; i < MAXN; ++i) if(kp[i]) break;

    return 2 * i - sum;
}
