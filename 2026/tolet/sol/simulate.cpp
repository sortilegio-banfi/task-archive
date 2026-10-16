#include <queue>
#include <vector>

using namespace std;

using ll = long long;

int N;
vector<int> V;

void acquista(int N, vector<int> P) {
    ::N = N;
    ::V = P;
}

int ispeziona(int K, int T) {
    priority_queue<int> q;
    for(int i = 0; i < N; ++i) {
        q.emplace(V[i]);
    }

    for(int t = 0; t < T; ++t) {
        vector<int> top;
        for(int k = 0; k < min(K, (int)q.size()); ++k) {
            top.emplace_back(q.top());
            q.pop();
        }

        for(auto x: top) {
            q.emplace(max(0, x - 1));
        }
    }

    return q.top();
}
