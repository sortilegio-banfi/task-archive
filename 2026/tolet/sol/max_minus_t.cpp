#include <vector>

using namespace std;

int a;

void acquista(int N, vector<int> P) {
    a = P[0];
    for(int i=0; i<N; i++) a = max(a, P[i]);
}

int ispeziona(int K, int T) {
    return max(0, a-T);
}
