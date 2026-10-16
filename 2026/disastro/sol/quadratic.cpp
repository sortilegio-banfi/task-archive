#include <vector>
#include <algorithm>

using namespace std;

pair<int, vector<int>> raccogli(int N, int K, vector<int> A) {
    vector<int> dp(N);
    vector<int> ar(N, -1);
    for(int i = 0; i < N; ++i) {
        dp[i] = A[i];
        for(int j = 0; j <= i - K; ++j) {
            if(dp[j] + A[i] > dp[i]) {
                ar[i] = j;
                dp[i] = dp[j] + A[i];
            }
        }
    }

    int ans = *max_element(dp.begin(), dp.end());
    int i = 0;
    while(dp[i] != ans) i++;

    vector<int> ch;

    while(i >= 0) {
        ch.push_back(i);
        i = ar[i];
    }

    return {ans, ch};
}
