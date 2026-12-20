#include <iostream>

using namespace std;

int N, M;
int r, c, d;
int room[52][52];

int dr[4] = {-1, 0, 1, 0};
int dc[4] = {0, 1, 0, -1};

/*
3 <= N, M <= 50

N : 방의 세로 크기
M : 방의 가로 크기

r, c : 로봇 청소기의 현재 위치
d    : 로봇 청소기가 바라보는 방향

방향
0 : 북쪽
1 : 동쪽
2 : 남쪽
3 : 서쪽

방의 상태
0 : 청소되지 않은 빈 칸
1 : 벽
2 : 청소가 완료된 칸

핵심 로직: 구현 + 시뮬레이션

*/

void input_data() {
    cin >> N >> M;
    cin >> r >> c >> d;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> room[i][j];
        }
    }
}

void process() {
    int cnt = 0;

    while (true) {

        if (room[r][c] == 0) {
            room[r][c] = 2;
            cnt++;
        }

        bool flag = false;

        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr < 0 || nr >= N || nc < 0 || nc >= M)
                continue;

            if (room[nr][nc] == 0) {
                flag = true;
                break;
            }
        }

        if (flag) {
            d = (d + 3) % 4;

            int nr = r + dr[d];
            int nc = c + dc[d];

            if (nr >= 0 && nr < N && nc >= 0 && nc < M
                && room[nr][nc] == 0) {
                r = nr;
                c = nc;
            }
        }
        else {
            int back = (d + 2) % 4;

            int nr = r + dr[back];
            int nc = c + dc[back];

            if (nr < 0 || nr >= N || nc < 0 || nc >= M
                || room[nr][nc] == 1) {
                break;
            }

            r = nr;
            c = nc;
        }
    }

    cout << cnt << '\n';
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    input_data();
    process();

    return 0;
}