#include <bits/stdc++.h>
using namespace std;

int N, difftot;
vector<int> V, prefix;

unsigned long long sum;

void acquista(signed N, vector<signed> P) {
    ::N = N;
    V.resize(N);
    for(int i = 0; i < N; ++i) {
        V[i] = P[i];
    }

    sort(V.begin(), V.end());
    prefix.resize(N + 1);
    for(int i = 0; i < N; i++) {
        prefix[i + 1] = prefix[i] + V[i];
    }
}

int sol(int l, int r, int target)
{
    //  cout << "l: " << l << " r: " << r << " target: " << target << endl;
    if(l>r) return INT_MAX;
    auto it=lower_bound(V.begin(), V.end(), target);
    int position=it-V.begin();
    int somma_da_diminuire=prefix[N]-prefix[position];
    int somma_obbiettivo=target*(N-position);
    //cout << "somma_da_diminuire: " << somma_da_diminuire << " somma_obbiettivo: " << somma_obbiettivo << endl;
    if(somma_da_diminuire-somma_obbiettivo<=difftot)
    {
        if(l==target) return target;
        return min(target, sol(l, target-1, (l+target-1)/2));
    }
    else
    {
        return sol(target+1, r, (target+1+r)/2);
    }
}

int ispeziona(signed K, signed T) {
    if(K==0 or T==0) return V[N-1];
    difftot=K*T;

    int valmin=V[N-1]-T;
    if(valmin<0) valmin=0;

    return sol(valmin, V[N-1], (valmin+V[N-1])/2);

}

// SAMPLE GRADER, DO NOT MODIFY

#ifndef EVAL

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

    acquista(N, P);

    for(auto [k, t]: Qs) {
        cout << ispeziona(k, t) << "\n";
    }
}

#endif /* EVAL */
