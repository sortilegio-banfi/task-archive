// @check-accepted: examples exponential
// @check-wrong-answer: same_weight no_limits
#include <vector>
#include <numeric>
#include <climits>
using namespace std;

int dividi(int N, vector<int> V) {
    int mn = INT_MAX;
    int sum = accumulate(V.begin(), V.end(), 0);

    for(int mask = 1; mask < (1 << N) - 1; ++mask) {
        int x = 0;
        for(int i = 0; i < N; ++i)
            x += V[i] * ((mask >> i) & 1);

        int a = x, b = sum - x;
        if(a < b) swap(a, b);

        mn = min(mn, a - b);
    }

    return mn;
}
