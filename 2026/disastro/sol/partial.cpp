#include <vector>

using namespace std;

pair<int, vector<int>> raccogli(int N, int K, vector<int> A) {
    vector<int> dp(N + 1);
    for(int i = 1; i <= N; ++i) {
        dp[i] = max(dp[i - 1], A[i - 1] + (i >= K ? dp[i - K] : 0));
    }

    return {dp[N], {}};
}
