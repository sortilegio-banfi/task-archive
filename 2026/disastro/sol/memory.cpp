#include <vector>
#include <algorithm>

using namespace std;

pair<int, vector<int>> raccogli(int N, int K, vector<int> A) {
    const int MAXA = *max_element(A.begin(), A.end());

    vector G(N, vector<int>(max(N, MAXA)));

    return {0, {}};
}
