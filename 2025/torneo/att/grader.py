from torneo import organizza, sfida, allea

def main():
    N, Q = map(int, input().split())
    S = input().strip()

    organizza(N, S)

    for _ in range(Q):
        t, a, b = map(int, input().split())
        if t == 2:
            allea(a, b)
        elif t == 1:
            print(sfida(a, b))

if __name__ == "__main__":
    main()
