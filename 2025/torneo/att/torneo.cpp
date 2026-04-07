#include <iostream>
#include <string>

using namespace std;

void organizza(int N, string T) {
    return;
}

int sfida(int a, int b) {
    return 73;
}

void allea(int a, int b) {
    return;
}

// GRADER DI ESEMPIO, NON MODIFICARE

#ifndef EVAL

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int N, Q; cin >> N >> Q;

    string S; cin >> S;

    organizza(N, S);

    while(Q--) {
        int t, a, b; cin >> t >> a >> b;

        if(t == 2)
            allea(a, b);
        else if(t == 1)
            cout << sfida(a, b) << "\n";
    }
}

#endif
