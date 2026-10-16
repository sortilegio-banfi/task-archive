#include <vector>
#include <iostream>

using namespace std;

void acquista(int N, vector<int> P);
int ispeziona(int K, int T);

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int N, Q; cin >> N >> Q;

    vector<int> P(N);
    for(auto &x: P) cin >> x;

    vector<pair<int, int>> Qs(Q);
    for(auto &[k, t]: Qs) {
        cin >> k >> t;
    }

    acquista(N, std::move(P));

    for(auto [k, t]: Qs) {
        cout << ispeziona(k, t) << "\n";
    }
}
