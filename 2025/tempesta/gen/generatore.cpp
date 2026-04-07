#include <array>
#include <random>
#include <cassert>
#include <iostream>
#include <algorithm>
using namespace std;

#define lf "\n"
#define _ << " " <<

using ll = long long;
using fl = float;

constexpr int MINN = 2;

const array<int, 6> MAXN = {
    0,
    (int)2e5,
    (int)2e5,
    (int)2e5,
    (int)3e3,
    (int)2e5
};

mt19937 rng;

ll wrand(ll n, ll k) {
    fl x = uniform_real_distribution<fl>(0, 1)(rng);

    ll val;

    if(k >= 0)
        val = fl(n) * fl(pow(x, fl(1) / fl(k + 1)));
    else val = fl(n) * (fl(1) - fl(pow(x, fl(1) / fl(1 - k))));

    return min(val, n - 1);
}

void generate_tree(int N, int skip, vector<int> &F, int weight) {
    for(int i = skip; i < N - 1; ++i)
        F[i] = wrand(i, weight);
    F[N - 1] = skip - 1;
}

void generate_adjacent(int N, vector<int> &F, int weight) {
    weight *= N;

    for(int i = 1; i < N - 1; ++i)
        F[i] = (N - 1) * wrand(2, weight);
    F[N - 1] = 0;
}

int main(int argc, char **argv) {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    array<int, 4> args;
    assert(argc == args.size() + 1);

    for(int i = 0; i < (int)args.size(); ++i)
        assert(sscanf(argv[i + 1], "%d", &args[i]));

    const auto &[N, K, S, seed] = args;

    assert(MINN <= N && N <= MAXN[S]);

    rng.seed(seed);

    int path_len;

    if(S == 1) path_len = 1;
    else if(S == 3) path_len = N - 2;
    else path_len = 1 + wrand(N - 2, K);
    vector<int> F(N); iota(F.begin(), F.end(), -1);

    int off_l = K != -73 && K != -70;
    int off_r = K != -73 && K != -71;
    // K == -73 => randomly permutated line
    // K == -70 => line, 0 is an endpoint
    // K == -71 => line, N-1 is an endpoint

    if(S <= 2 || K == -73); else generate_tree(N, path_len, F, 0);
    if(S == 1) generate_adjacent(N, F, K);

    vector<int> P(N);
    iota(P.begin(), P.end(), 0);

    if(N > 2) shuffle(P.begin() + off_l, P.end() - off_r, rng);

    vector<array<int, 2>> ed(N - 1);
    for(int i = 1; i < N; ++i)
        ed[i - 1] = {P[i], P[F[i]]};

    shuffle(ed.begin(), ed.end(), rng);

    cout << N << lf;
    for(auto [a, b]: ed) {
        if(wrand(2, 0) == 1) swap(a, b);

        cout << a _ b << lf;
    }
}
