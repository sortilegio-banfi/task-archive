// @check-accepted: examples quadratic
// @check-time-limit-exceeded: same_side no_limits
#include <string>
using namespace std;

int ribalta(int N, string S) {
    int mx = 0;
    for(int i = 0; i <= N; ++i) {
        int cnt = 0;
        for(int j = 0; j < i; ++j)
            cnt += 1 - (S[j] - '0');
        for(int j = i; j < N; ++j)
            cnt += S[j] - '0';

        mx = max(mx, cnt);
    }

    return mx;
}
