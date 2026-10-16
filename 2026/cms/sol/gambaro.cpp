#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;
#define all(x) begin(x),end(x)

vector<pair<int, int>> stila(int N, int M, int Q, vector<int> C,
        vector<int> T, vector<int> S) {
    vector<vector<int>> V(N, vector<int>(M));

    while(Q--) {
        V[C[Q]][T[Q]] = max(V[C[Q]][T[Q]], S[Q]);
    }

    vector<int> s(N);

    for(int i=0; i<N; i++)
        s[i] = accumulate(all(V[i]), 0);

    vector<int> id(N);
    iota(all(id), 0);
    sort(all(id), [&](int i, int j){return s[i] > s[j];});

    vector<pair<int, int>> ans(N);

    for(int i=0; i<N; i++) {
        ans[i] = {id[i], s[id[i]]};
    }

    return ans;
}
