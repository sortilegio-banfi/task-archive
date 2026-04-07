// @check-accepted: same_weight
// @check-wrong-answer: examples exponential no_limits
#include <vector>
using namespace std;

int dividi(int N, vector<int> V) {
    return N&1 ? V[0] : 0;
}
