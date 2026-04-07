// @check-wrong-answer: examples same_weight exponential no_limits
#include <numeric>
#include <vector>
using namespace std;

int dividi(int N, vector<int> V) {
    int sum = accumulate(V.begin(), V.end(), 0);

    return sum&1;
}
