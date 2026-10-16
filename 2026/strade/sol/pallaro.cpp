#include <bits/stdc++.h>
#define ll long long
using namespace std;

int desospettisciti(int N, int M, int K, vector<int> A, vector<int> B)
{
    vector<vector<int>> grafo(N);
    vector<vector<int>> antigrafo(N);
    for(int i=0;i<M;i++)
    {
        grafo[A[i]].push_back(B[i]);
        antigrafo[B[i]].push_back(A[i]);
    }
    priority_queue<array<ll,3>> pq;// npeso node continuo
    ll max_=(ll)sqrt(2*K)+7;
    vector<vector<int>> dist(N,vector<int> (max_,1e9));
    dist[0][0]=0;
    pq.push({0,0,0});

    while(!pq.empty())
    {
        auto [d,node,c]=pq.top();
        pq.pop();
        d=-d;
        if(d>dist[node][c])
        {
            continue;
        }
        for(auto v:grafo[node])
        {
            if(d<dist[v][0])
            {
                dist[v][0]=d;
                pq.push({-d,v,0});
            }
        }
        for(auto v:antigrafo[node])
        {
            if(c+1<max_ and  d+c+1<dist[v][c+1] and d+c+1<=K )
            {
                dist[v][c+1]=d+c+1;
                pq.push({-(d+c+1),v,c+1});
            }
        }
    }
    ll min_=K+1;
    for(auto &x:dist[N-1])
    {
        min_=min(min_,(ll)x);
        //cout<<x<<" ";
    }
    if(min_==K+1)
    {
        return -1;
    }
    return min_;
}

// SAMPLE GRADER, DO NOT MODIFY

#ifndef EVAL

int main() {
    ifstream cin("input.txt");
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int N, M, K;
    cin >> N >> M >> K;

    vector<int> A(M), B(M);

    for(int i=0; i<M; i++)
        cin >> A[i] >> B[i];

    cout << desospettisciti(N, M, K, A, B) << "\n";
}

#endif /* EVAL */
