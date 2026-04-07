// @check-accepted: adjacent
// @check-wrong-answer: examples line nearly_line quadratic no_limits
#include <vector>
using namespace std;

long long atterra(int N, vector<int> U, vector<int> V) {
    if(N == 2) return -1;

    vector<int> dg(N);
    for(auto x: U) dg[x]++;
    for(auto x: V) dg[x]++;

    return 4 - (dg[0] > 1) - (dg[N - 1] > 1);
}
