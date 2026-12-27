#include <iostream>

using namespace std;

int N;
int cnt = 0;

bool col[15];
bool diagonal1[30];
bool diagonal2[30];

/*
1 <= N < 15

N : 체스판의 크기 (N x N)
cnt : N개의 퀸을 서로 공격할 수 없게 배치하는 경우의 수

퀸의 이동:
1. 같은 행에 있는 다른 퀸을 공격할 수 있다.
2. 같은 열에 있는 다른 퀸을 공격할 수 있다.
3. 같은 대각선에 있는 다른 퀸을 공격할 수 있다.

핵심 로직: DFS(백트래킹) + 가지치기

*/

void input_data() {
    cin >> N;
}

void process(int row) {
    if (row == N) {
        cnt++;
        return;
    }

    for (int i = 0; i < N; i++) {
        int d1 = row + i;
        int d2 = row - i + N - 1;

        if (col[i] || diagonal1[d1] || diagonal2[d2])
            continue;

        col[i] = true;
        diagonal1[d1] = true;
        diagonal2[d2] = true;

        process(row + 1);

        col[i] = false;
        diagonal1[d1] = false;
        diagonal2[d2] = false;
    }
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    input_data();

    process(0);

    cout << cnt << '\n';

    return 0;
}