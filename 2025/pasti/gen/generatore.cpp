#include <array>
#include <random>
#include <cassert>
#include <iostream>

using namespace std;

#define lf "\n"
#define _ << " " <<

using ll = long long;
using fl = double;

constexpr int MINN = 2;

const array<int, 4> MAXN = {
    0,
    (int)1.0e4,
    (int)2.0e1,
    (int)1.0e4,
};

const array<int, 4> MAXK = {
    0,
    (int)1.0e4,
    (int)1.0e4,
    (int)1.0e4,
};

mt19937 rng;

ll wrand(ll n, ll k) {
    fl x = uniform_real_distribution<fl>(0, 1)(rng);

    if(k >= 0)
        return fl(n) * fl(pow(x, fl(1) / fl(k + 1)));
    else return fl(n) * (fl(1) - fl(pow(x, fl(1) / fl(1 - k))));
}

void gen_random(int N, int K, vector<int> &V) {
    K = max(1 + (int)wrand(K - 1, K - K/N), N);

    V.resize(N);

    for(int i = 0; i < N - 1; ++i) {
        int left = N - i;
        const int KN = max(1, K / left);

        int lo_dist = KN;
        int hi_dist = K - KN;

        int lo = 1 + wrand(KN, lo_dist);
        int hi = KN + wrand(K - left - KN, -hi_dist);

        int x = rng()&1 ? lo : hi;

        V[i] = x;

        K -= x;
    }

    cerr << K << endl;

    V[N - 1] = K;
}

void gen_same_weight(int N, int K, vector<int> &V) {
    int x = 1 + wrand((K / N) - 1, 0);

    V.assign(N, x);
}

int main(int argc, char **argv) {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    array<int, 4> args;
    assert(argc == args.size() + 1);

    for(int i = 0; i < (int)args.size(); ++i)
        assert(sscanf(argv[i + 1], "%d", &args[i]));

    auto &[N, K, S, seed] = args;

    assert(MINN <= N && N <= MAXN[S]);
    assert(N    <= K && K <= MAXK[S]);

    mt19937 rng(seed);

    vector<int> V;

    (S == 1 ? gen_same_weight : gen_random)(N, K, V);

    cout << N << lf;
    for(int i = 0; i < N - 1; ++i)
        cout << V[i] << " ";
    cout << V[N - 1] << lf;
}
