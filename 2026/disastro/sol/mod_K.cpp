#include <vector>
#include <algorithm>

using namespace std;

pair<int, vector<int>> raccogli(int N, int K, vector<int> A) {
    vector<int> x(K);
    for(int i = 0; i < N; ++i) {
        x[i % K] += A[i];
    }

    return {*max_element(x.begin(), x.end()), {}};
}
