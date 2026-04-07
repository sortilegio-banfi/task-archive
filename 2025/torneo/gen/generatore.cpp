#include <array>
#include <random>
#include <cassert>
#include <iostream>
#include <algorithm>

using namespace std;

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

#define lf "\n"
#define _ << " " <<

using ll = long long;
using fl = float;

constexpr int MINN = 2;
constexpr int MINQ = 1;

const array<int, 6> MAXN = {
    0,
    (int)2.0e5,
    (int)1.0e2,
    (int)7.5e3,
    (int)7.5e3,
    (int)2.0e5,
};

const array<int, 6> MAXQ = {
    0,
    (int)5.0e5,
    (int)2.0e2,
    (int)1.5e4,
    (int)5.0e5,
    (int)5.0e5,
};

using ordered_set = tree<
    int,
    null_type,
    less<int>,
    rb_tree_tag,
    tree_order_statistics_node_update
>;

struct Teams {
    void init(int N) {
        teams.resize(N);
        lead.resize(N);

        for(int i = 0; i < N; ++i) {
            s.insert(i);

            lead[i] = i;
            teams[i].push_back(i);
        }
    }

    int get_ith(int i) { return *s.find_by_order(i); }
    int count(void) { return s.size(); }

    int size(int team) { return teams[team].size(); }
    int member(int team, int i) { return teams[team][i]; }

    void merge(int u, int v) {
        u = lead[u];
        v = lead[v];

        assert(u != v);

        if(teams[u].size() < teams[v].size()) swap(u, v);

        for(auto x: teams[v]) {
            teams[u].push_back(x);
            lead[x] = u;
        }

        s.erase(v);
        teams[v].clear();
    }

    ordered_set s;

    vector<int> lead;
    vector<vector<int>> teams;
};

Teams teams;
mt19937 rng;

ll wrand(ll n, ll k) {
    fl x = uniform_real_distribution<fl>(0, 1)(rng);

    ll val;

    if(k >= 0)
        val = fl(n) * fl(pow(x, fl(1) / fl(k + 1)));
    else val = fl(n) * (fl(1) - fl(pow(x, fl(1) / fl(1 - k))));

    return min(val, n - 1);
}

inline char gen_char(void) {
    const array<char, 3> tbl = {'S', 'C', 'F'};

    return tbl[wrand(3, 0)];
}

string gen_random_string(int N) {
    string T; T.resize(N);

    for(auto &c: T)
        c = gen_char();

    return T;
}

string gen_same_string(int N) {
    return string(N, gen_char());
}

bool choose(int a, int b) {
    return wrand(a + b, 0) >= a;
}

array<int, 2> choose_2(int K) {
    int N = teams.count();

    int idx_u = wrand(N,     K);
    int idx_v = wrand(N - 1, K);

    idx_v += idx_v >= idx_u;

    int u = teams.get_ith(idx_u);
    int v = teams.get_ith(idx_v);

    int u_sz = teams.size(u);
    int v_sz = teams.size(v);

    int a = teams.member(u, wrand(u_sz, 0));
    int b = teams.member(v, wrand(v_sz, 0));

    return {a, b};
}

void gen_queries(int N, int Q, vector<array<int, 3>> &Qs) {
    int Q_a = N - 2;
    int Q_s = Q;

    for(int i = 0; i < Q_a; ++i) {
        int T = teams.count();

        int idx_u = i&1;
        int idx_v = 2 + wrand(T - 2, 0);

        int u = teams.get_ith(idx_u);
        int v = teams.get_ith(idx_v);

        int u_sz = teams.size(u);
        int v_sz = teams.size(v);

        int a = teams.member(u, wrand(u_sz, 0));
        int b = teams.member(v, wrand(v_sz, 0));

        Qs.push_back({2, a, b});
        teams.merge(a, b);

        auto [x, y] = choose_2(-N);

        Qs.push_back({1, x, y});
    }

    Q_s -= Q_a;

    while(Q_s--) {
        auto [a, b] = choose_2(0);

        Qs.push_back({1, a, b});
    }
}

int main(int argc, char **argv) {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    array<int, 4> args;
    assert(argc == args.size() + 1);

    for(int i = 0; i < (int)args.size(); ++i)
        assert(sscanf(argv[i + 1], "%d", &args[i]));

    auto &[N, Q, S, seed] = args;

    assert(MINN <= N && N <= MAXN[S]);
    assert(MINQ <= Q && Q <= MAXQ[S]);

    Q -= N - 2;

    teams.init(N);
    rng.seed(seed);

    string T = (S == 1 ? gen_same_string : gen_random_string)(N);

    vector<array<int, 3>> Qs;

    gen_queries(N, Q, Qs);

    vector<int> P(N);
    iota(P.begin(), P.end(), 0);
    shuffle(P.begin(), P.end(), rng);

    for(auto &[_t, a, b]: Qs)
        a = P[a], b = P[b];

    cout << N _ Qs.size() << lf;
    cout << T << lf;

    for(auto [t, a, b]: Qs) {
        if(wrand(2, 0)) swap(a, b);

        cout << t _ a _ b << lf;
    }
}
