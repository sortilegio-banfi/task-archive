#include <queue>
#include <vector>

using namespace std;

using ll = long long;

constexpr int MAXK = 10;
constexpr int MAXT = 30'000;

vector ans(MAXK + 1, vector<int>(MAXT + 1));

void acquista(int N, vector<int> P) {
    for(int K = 0; K <= MAXK; ++K) {
        priority_queue<int> q;
        for(int i = 0; i < N; ++i) {
            q.emplace(P[i]);
        }

        for(int t = 0; t <= MAXT; ++t) {
            ans[K][t] = q.top();

            vector<int> top;
            for(int k = 0; k < min(K, (int)q.size()); ++k) {
                top.emplace_back(q.top());
                q.pop();
            }

            for(auto x: top) {
                q.emplace(max(0, x - 1));
            }
        }
    }
}

int ispeziona(int K, int T) {
    return ans[K][T];
}
