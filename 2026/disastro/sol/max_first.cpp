#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

pair<int, vector<int>> raccogli(int N, int K, vector<int> A) {
    vector<int> ord(N);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int i, int j) -> bool {
        return A[i] == A[j] ? i < j : A[i] > A[j];
    });

    int x = 0;
    vector<bool> kill(N);
    for(auto i: ord) {
        if(kill[i]) continue;

        x += A[i];
        for(int j = max(0, i - K); j < min(N, i + K); ++j) {
            kill[j] = 1;
        }
    }

    return {x, {}};
}
