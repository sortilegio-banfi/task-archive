from tempesta import atterra

def main():
    N = int(input())

    U = []
    V = []

    for _ in range(N - 1):
        u, v = map(int, input().split())

        U.append(u)
        V.append(v)

    print(atterra(N, U, V))

if __name__ == '__main__':
    main()
