#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cassert>

using namespace std;

#define            CORRECT "translate:success"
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

    int N, M;
    if(fscanf(input, "%d %d", &N, &M) != 2) {
        err("Failed to read N and M from input file.");
    }

    vector<int> score(N);
    for(int i = 0; i < N; ++i) {
        int p, x;
        if(fscanf(master_output, "%d %d", &p, &x) != 2) {
            err("Failed to read p and x from master output.");
        }

        if(p < 0 || p >= N) {
            err("Master output is invalid.");
        }

        score[p] = x;
    }

    vector<int> P(N), X(N);
    for(int i = 0; i < N; ++i) {
        if(fscanf(contestant_output, "%d %d", &P[i], &X[i]) != 2) {
            grade(0.0, PROTOCOL_VIOLATION);
        }
    }

    char dummy;
    if(fscanf(contestant_output, " %c", &dummy) == 1) {
        grade(0.0, PROTOCOL_VIOLATION);
    }

    int previous = M * 100;
    for(int i = 0; i < N; ++i) {
        if(P[i] < 0 || P[i] >= N) {
            grade(0.0, WRONG_ANSWER);
        }

        if(score[P[i]] != X[i] || X[i] > previous) {
            grade(0.0, WRONG_ANSWER);
        }

        previous = X[i];
    }

    grade(1.0, CORRECT);
}
