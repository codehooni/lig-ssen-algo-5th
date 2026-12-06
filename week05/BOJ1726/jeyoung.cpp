#include <iostream>
#include <queue>
#include <cstring>
using namespace std;

//도저히 모르겠어서 gpt을 사용헀습니다
//사실 아직도 gpt풀이가 이해가 잘 안됩니다
//월요일까지 이해해서 오겠습니다


struct Robot {
    int x, y, dir;
};

int board[101][101];
int dist[101][101][5];

// 1: 동, 2: 서, 3: 남, 4: 북
int dx[5] = {0, 0, 0, 1, -1};
int dy[5] = {0, 1, -1, 0, 0};

int turnLeft[5]  = {0, 4, 3, 1, 2};
int turnRight[5] = {0, 3, 4, 2, 1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M, N;
    cin >> M >> N;

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            cin >> board[i][j];
        }
    }

    int sx, sy, sd, ex, ey, ed;
    cin >> sx >> sy >> sd;
    cin >> ex >> ey >> ed;
    --sx; --sy;
    --ex; --ey;

    memset(dist, -1, sizeof(dist));

    queue<Robot> q;
    q.push({sx, sy, sd});
    dist[sx][sy][sd] = 0;

    while (!q.empty()) {
        Robot cur = q.front();
        q.pop();

        int x = cur.x;
        int y = cur.y;
        int dir = cur.dir;
        int cost = dist[x][y][dir];

        if (x == ex && y == ey && dir == ed) {
            cout << cost << '\n';
            return 0;
        }

        // 명령 1: 왼쪽 또는 오른쪽으로 90도 회전
        for (int nd : {turnLeft[dir], turnRight[dir]}) {
            if (dist[x][y][nd] != -1) {
                continue;
            }

            dist[x][y][nd] = cost + 1;
            q.push({x, y, nd});
        }

        // 명령 2: 현재 방향으로 1~3칸 전진
        for (int k = 1; k <= 3; k++) {
            int nx = x + dx[dir] * k;
            int ny = y + dy[dir] * k;

            if (nx < 0 || ny < 0 || nx >= M || ny >= N) {
                break;
            }

            // 중간에 벽이 있으면 그 너머도 갈 수 없음
            if (board[nx][ny] == 1) {
                break;
            }

            // 이미 방문한 칸이어도 그 너머는 확인해야 함
            if (dist[nx][ny][dir] != -1) {
                continue;
            }

            dist[nx][ny][dir] = cost + 1;
            q.push({nx, ny, dir});
        }
    }
}