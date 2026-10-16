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

def check_line(N, M, K, A, B):
    assert M == N - 1

    for e in range(M):
        assert min(A[e], B[e]) == e
        assert max(A[e], B[e]) == e + 1

    return

def run(f, st_name):
    global lines, next_line
    lines = f.readlines()
    next_line = 0

    N, M, K = read_int_line(3)

    assert 2 <= N <= globals()["MAXN"]
    assert 0 <= M <= globals()["MAXM"]
    assert 0 <= K <= globals()["MAXK"]

    A = [-1] * M
    B = [-1] * M
    for e in range(M):
        A[e], B[e] = read_int_line(2)

        assert 0 <= A[e] < N
        assert 0 <= B[e] < N

    if st_name == "line": check_line(N, M, K, A, B)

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
