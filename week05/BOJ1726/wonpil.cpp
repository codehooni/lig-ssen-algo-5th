
#include <iostream>
#include <queue>
#include <cstring>

using namespace std;

struct Node {
    int x;
    int y;
    int dir;
};

int land[102][102];
int dist[102][102][5];

int dx[5] = {0, 0, 0, 1, -1};
int dy[5] = {0, 1, -1, 0, 0};

int leftDir[5] = {0, 4, 3, 1, 2};
int rightDir[5] = {0, 3, 4, 2, 1};

int BFS(int n, int m, Node s, Node e) {
    memset(dist, -1, sizeof(dist));

    queue<Node> q;
    q.push(s);
    dist[s.x][s.y][s.dir] = 0;

    while (!q.empty()) {
        Node cur = q.front();
        q.pop();

        int x = cur.x;
        int y = cur.y;
        int dir = cur.dir;
        int cnt = dist[x][y][dir];

        if (x == e.x && y == e.y && dir == e.dir) {
            return cnt;
        }

        for (int k = 1; k <= 3; k++) {
            int nx = x + dx[dir] * k;
            int ny = y + dy[dir] * k;

            if (nx < 1 || ny < 1 || nx > n || ny > m)
                break;

            if (land[nx][ny] == 1)
                break;

            if (dist[nx][ny][dir] != -1)
                continue;

            dist[nx][ny][dir] = cnt + 1;
            q.push({nx, ny, dir});
        }

        int turns[2] = {leftDir[dir], rightDir[dir]};

        for (int i = 0; i < 2; i++) {
            int nd = turns[i];

            if (dist[x][y][nd] != -1)
                continue;

            dist[x][y][nd] = cnt + 1;
            q.push({x, y, nd});
        }
    }

    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin >> land[i][j];
        }
    }

    Node start, end;

    cin >> start.x >> start.y >> start.dir;
    cin >> end.x >> end.y >> end.dir;

    cout << BFS(n, m, start, end) << '\n';

    return 0;
}
