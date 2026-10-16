#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

vector<pair<int, int>> stila(int N, int M, int Q, vector<int> C,
        vector<int> T, vector<int> S) {
    vector<int> s(N);
    for(int i = 0; i < Q; ++i) {
        s[C[i]] += 100;
    }

    vector<int> ord(N);
    iota(ord.begin(), ord.end(), 0);

    sort(ord.begin(), ord.end(), [&](int i, int j) -> bool {
        return s[i] > s[j];
    });

    vector<pair<int, int>> R(N);
    for(int i = 0; i < N; ++i) {
        R[i] = {ord[i], s[ord[i]]};
    }

    return R;
}
