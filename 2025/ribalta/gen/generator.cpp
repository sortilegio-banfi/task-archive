#include <array>
#include <random>
#include <string>
#include <cassert>
#include <iostream>

using namespace std;

#define lf "\n"
#define _ << " " <<

using ll = long long;
using fl = double;

constexpr int MINN = 1;

const array<int, 4> MAXN = {
    0,
    (int)2.0e5,
    (int)3.0e3,
    (int)2.0e5,
};

mt19937 rng;

ll wrand(ll n, ll k) {
    fl x = uniform_real_distribution<fl>(0, 1)(rng);

    if(k >= 0)
        return fl(n) * fl(pow(x, fl(1) / fl(k + 1)));
    else return fl(n) * (fl(1) - fl(pow(x, fl(1) / fl(1 - k))));
}

string gen_random(int N, int K) {
    string T(N, '0');

    for(auto &c: T)
        c += wrand(2, K);

    return T;
}

string gen_same(int N, int K) {
    return string(N, K + '0');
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

    rng.seed(seed);

    string T = (S == 1 ? gen_same : gen_random)(N, K);

    cout << N << lf;
    cout << T << lf;
}
