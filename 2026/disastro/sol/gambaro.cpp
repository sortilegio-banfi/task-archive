#include <vector>
using namespace std;

pair<int, vector<int>> raccogli(int N, int K, vector<int> A) {
    vector<int> dp(N), ar(N);

    for(int i = 0; i < N; i++) {
        dp[i] = A[i];
        ar[i] = i;
        if(i > 0 && dp[i-1] > dp[i])
            dp[i] = dp[i-1], ar[i] = ar[i-1];
        if(i >= K && dp[i-K] + A[i] > dp[i])
            dp[i] = dp[i-K] + A[i], ar[i] = i;
    }

    vector<int> ch;

    int i=N-1;
    while(i >= 0) {
        ch.push_back(ar[i]);
        i = ar[i]-K;
    }

    return {dp.back(), ch};
}