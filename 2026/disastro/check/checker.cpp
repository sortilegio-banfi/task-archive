#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <algorithm>

using namespace std;

#define            CORRECT "translate:success"
#define  PARTIALLY_CORRECT "translate:partial"
#define       WRONG_ANSWER "translate:wrong"
#define PROTOCOL_VIOLATION "Protocol violation."

FILE *input, *master_output, *contestant_output;

[[noreturn]] void err(const char *msg) {
    printf("%f\n", 0.0);
    fprintf(stderr, "%s\n", msg);

    exit(EXIT_FAILURE);
}

[[noreturn]] void grade(float score, const char *msg) {
    fclose(input);
    fclose(master_output);
    fclose(contestant_output);

    printf("%f\n", score);
    fprintf(stderr, "%s\n", msg);

    exit(EXIT_SUCCESS);
}

int main(int argc, char **argv) {
    input             = fopen(argv[1], "r");
    master_output     = fopen(argv[2], "r");
    contestant_output = fopen(argv[3], "r");

    if(input == NULL) {
        err("Failed to open input file.");
    }

    if(master_output == NULL) {
        err("Failed to open master output file.");
    }

    if(contestant_output == NULL) {
        err("Failed to open contestant output file.");
    }

    int N, K;
    if(fscanf(input, "%d %d", &N, &K) != 2) {
        err("Failed to read N and K from input file.");
    }

    vector<int> A(N);
    for(int i = 0; i < N; ++i) {
        if(fscanf(input, "%d", &A[i]) != 1) {
            err("Failed to read array A from input file.");
        }
    }

    int master_S;
    if(fscanf(master_output, "%d", &master_S) != 1) {
        err("Failed to read S from master output.");
    }

    int contestant_S;
    if(fscanf(contestant_output, "%d", &contestant_S) != 1) {
        grade(0.0, PROTOCOL_VIOLATION);
    }

    int M;
    if(fscanf(contestant_output, "%d", &M) != 1 || M < 0) {
        grade(0.0, PROTOCOL_VIOLATION);
    }

    vector<int> R(M);
    for(int i = 0; i < M; ++i) {
        if(fscanf(contestant_output, "%d", &R[i]) != 1) {
            grade(0.0, PROTOCOL_VIOLATION);
        }
    }

    char dummy;
    if(fscanf(contestant_output, " %c", &dummy) == 1) {
        grade(0.0, PROTOCOL_VIOLATION);
    }

    if(master_S != contestant_S) {
        grade(0.0, WRONG_ANSWER);
    }

    int S = 0;
    for(int i = 0; i < M; ++i) {
        if(R[i] < 0 || R[i] >= N) {
            grade(0.6, PARTIALLY_CORRECT);
        }

        S += A[R[i]];
    }

    if(contestant_S != S) {
        grade(0.6, PARTIALLY_CORRECT);
    }

    sort(R.begin(), R.end());
    for(int i = 1; i < M; ++i) {
        if(R[i] - R[i - 1] < K) {
            grade(0.6, PARTIALLY_CORRECT);
        }
    }

    grade(1.0, CORRECT);
}
