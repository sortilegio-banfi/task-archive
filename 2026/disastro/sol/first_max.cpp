#include <vector>
#include <algorithm>

using namespace std;

pair<int, vector<int>> raccogli(int N, int K, vector<int> A) {
    int x = 0;
    vector<int> choose;

    for(int i = 0; i < N;) {
        int j = max_element(
            A.begin() + i,
            A.begin() + min(N, i + K)
        ) - A.begin();

        x += A[j];
        choose.push_back(j);
        i = j + K;
    }

    return {x, choose};
}
