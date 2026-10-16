#include <vector>
#include <queue>
using namespace std;

int desospettisciti(int N, int M, int K, vector<int> A, vector<int> B) {
    vector<vector<int>> G(N), rG(N);

    for(int i=0; i<M; i++) {
        G[A[i]].push_back(B[i]);
        rG[B[i]].push_back(A[i]);
    }

    vector dist = vector(3, vector<int>(N, K + 1));

    dist[0][0] = 0;
    priority_queue<pair<int,int>, vector<pair<int, int>>,
        greater<pair<int, int>>> pq;
    pq.emplace(0, 0);

    while(!pq.empty()) {
        auto [d, n] = pq.top();
        pq.pop();

        int v = n%N;
        int k = n/N;

        if(dist[k][v] != d) continue;
        if(v == N-1) return d;

        for(int u: G[v]) {
            if(dist[0][u] > d) {
                dist[0][u] = d;
                pq.emplace(d, u);
            }
        }

        if(k != 2) {
            k++;
            for(int u: rG[v]) {
                if(dist[k][u] > d+k) {
                    dist[k][u] = d+k;
                    pq.emplace(d + k, u + N*k);
                }
            }
        }
    }

    return -1;
}
