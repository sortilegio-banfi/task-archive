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

def check_non_increasing(N, K, A):
    for i in range(N - 1):
        assert A[i] >= A[i + 1]

    return

def run(f, st_name):
    global lines, next_line
    lines = f.readlines()
    next_line = 0

    N, K = read_int_line(2)

    assert 1 <= N <= globals()["MAXN"]
    assert 1 <= K <= N

    A = list(read_int_line(N))

    for i in range(N):
        assert A[i] <= globals()["MAXA"]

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
