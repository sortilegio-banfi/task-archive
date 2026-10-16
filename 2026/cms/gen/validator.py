#!/usr/bin/env python3

import sys, tomllib

lines = []
next_line = 0

def read_int_line(count):
    global lines, next_line
    assert len(lines) > next_line

    line = lines[next_line].strip()
    next_line += 1

    data = line.split()
    assert len(data) == count

    if count == 1:
        return int(data[0])
    else:
        return map(int, data)

def check_first_try(N, M, Q, C, P, X):
    for q in range(Q):
        assert X[q] == 100

    return

def check_non_decreasing(N, M, Q, C, P, X):
    V = [[0] * M] * N

    for q in range(Q):
        assert V[C[q]][P[q]] <= X[q]
        V[C[q]][P[q]] = X[q]

    return

def run(f, st_name):
    global lines, next_line
    lines = f.readlines()
    next_line = 0

    N, M, Q = read_int_line(3)

    assert 1 <= N <= globals()["MAXN"]
    assert 1 <= M <= globals()["MAXM"]
    assert N * M <= globals()["MAXNM"]
    assert 0 <= Q <= globals()["MAXQ"]

    C = list(read_int_line(Q))
    P = list(read_int_line(Q))
    X = list(read_int_line(Q))

    for q in range(Q):
        assert 0 <= C[q] < N
        assert 0 <= P[q] < M
        assert 0 <= X[q] <= 100

    if st_name ==     "first_try": check_first_try(N, M, Q, C, P, X)
    if st_name == "non_decrasing": check_non_decreasing(N, M, Q, C, P, X)

    assert len(lines) == next_line

    return

if __name__ == "__main__":
    with open("gen.toml", "rb") as f_toml:
        conf = tomllib.load(f_toml)

        globals().update(
            {k: v for k, v in conf.items() if not isinstance(v, dict)}
        )

        st_name = sys.argv[2] if len(sys.argv) > 2 else None
        if st_name and st_name in conf.get("subtask", {}):
            globals().update(conf["subtask"][st_name])

    with open(sys.argv[1], "r") as f_in:
        run(f_in, st_name)
