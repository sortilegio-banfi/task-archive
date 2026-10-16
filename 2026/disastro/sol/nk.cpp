#include <vector>
#include <algorithm>

using namespace std;

pair<int, vector<int>> raccogli(int N, int K, vector<int> A) {
    vector<int> dp(N);
    for(int i = 0; i < N; ++i) {
        dp[i] = A[i];
        for(int j = max(0, i - 2 * K + 1); j <= i - K; ++j) {
            dp[i] = max(dp[i], dp[j] + A[i]);
        }
    }

    return {*max_element(dp.begin(), dp.end()), {}};
}
