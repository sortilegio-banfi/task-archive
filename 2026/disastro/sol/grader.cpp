#include <vector>
#include <iostream>

using namespace std;

pair<int, vector<int>> raccogli(int N, int K, vector<int> A);

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int N, K; cin >> N >> K;

    vector<int> A(N);
    for(auto &x: A) cin >> x;

    auto [S, R] = raccogli(N, K, std::move(A));

    cout << S << "\n";

    cout << R.size();
    for(auto i: R) {
        cout << " " << i;
    }

    cout << "\n";
}