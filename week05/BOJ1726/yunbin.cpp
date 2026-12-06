#include <iostream>
#include <queue>
using namespace std;

/*

핵심 로직
행, 열, 방향을 큐에 넣고 BFS를 돌린다. 제자리에서 왼쪽이나 오른쪽으로 90도 돌거나,
지금 보는 방향으로 1~3칸 가는 걸 각각 명령 한 번으로 센다.
이동하다 벽이나 맵 밖을 만나면 거기서 멈추고, 이미 방문한 칸이면 그 칸만 건너뛴다.
목표 위치랑 방향이 둘 다 맞는 상태를 처음 꺼냈을 때의 명령 횟수가 답이다.

선택 근거
문제를 풀면서 느끼는건데 bfs에 특정 조건이 추가되면 고민이 많아지는 것 같다.
이번 문제는 방향이라는 조건이 추가되었는데 3차원 배열을 사용하기로 했다. 음 근데 다시 생각해보면
같은 칸에 도착해도 동쪽을 보고 있을 때 갈 수 있는 곳이랑 서쪽을 보고 있을 때 갈 수 있는 곳이 다르다.
여기서 위치만 방문 처리하면 제자리에서 방향만 돌린 경우도 이미 방문했다고 해버린다. 그래서 행, 열에 방향까지 넣었다.
bfs에 특정 조건이 추가되면 그 조건에 따라 같은 칸에서 할 수 있는 일이 달라지는지 보고,
3차원 배열 사용하는 걸 적극적으로 생각하는 게 좋은 거 같다. 이에 익숙해지자.

기존 bfs 또한 반복문에서 방향을 서로 다르게 해서 한 칸씩 탐색하는 구조이다.
이번 문제를 자세히 보면 방향을 정하고 이동한다. 이게 기존 bfs랑 매우 유사하다.
그래서 기존 bfs를 생각하면서 지금 보고 있는 쪽으로 이동하는 경우랑, 자리는 그대로 두고 방향만 바꾸는 경우를 나눠봤다.
앞으로 1칸이든 3칸이든 한 번에 가면 명령 한 번이고 회전도 명령 한 번이라 큐에서 먼저 나온 게 최소 횟수가 된다.
추가로 방향은 90도로만 움직일 수 있다. 돌아서 반대쪽을 보려면 두 번 돌아야 해서 왼쪽, 오른쪽만 바로 넣었다.

AI 활용
글 정리에 도움을 받았다.

*/

typedef struct Node
{
    int r, c, direction, cnt;

    Node(int r, int c, int direction, int cnt)
    {
        this->r = r;
        this->c = c;
        this->direction = direction;
        this->cnt = cnt;
    }
} node;

int map[101][101];
bool visited[101][101][5];

int dr[5] = {0, 0, 0, 1, -1};
int dc[5] = {0, 1, -1, 0, 0};

int leftD[5] = {0, 4, 3, 1, 2};
int rightD[5] = {0, 3, 4, 2, 1};

int main(void)
{
    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            cin >> map[i][j];
        }
    }

    int startR, startC, startD;
    int finishR, finishC, finishD;

    cin >> startR >> startC >> startD;
    cin >> finishR >> finishC >> finishD;

    queue<node> que;

    visited[startR][startC][startD] = true;
    que.push({startR, startC, startD, 0});

    while (!que.empty())
    {
        auto [curR, curC, curD, count] = que.front();
        que.pop();

        if (curR == finishR && curC == finishC && curD == finishD)
        {
            cout << count;
            return 0;
        }

        int nextD[2] = {leftD[curD], rightD[curD]};

        for (int i = 0; i < 2; i++)
        {
            int nd = nextD[i];

            if (visited[curR][curC][nd])
                continue;

            visited[curR][curC][nd] = true;
            que.push({curR, curC, nd, count + 1});
        }

        for (int i = 1; i <= 3; i++)
        {
            int nr = curR + dr[curD] * i;
            int nc = curC + dc[curD] * i;

            if (nr < 1 || nr > n || nc < 1 || nc > m)
                break;

            if (map[nr][nc] == 1)
                break;

            if (visited[nr][nc][curD])
                continue;

            visited[nr][nc][curD] = true;
            que.push({nr, nc, curD, count + 1});
        }
    }

    return 0;
}
