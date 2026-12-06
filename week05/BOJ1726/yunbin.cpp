#include <iostream>
#include <queue>
using namespace std;

/*
문제를 풀면서 느끼는건데 bfs에 특정 조건이 추가되면 고민이 많아지는 것 같다.
이번 문제는 방향이라는 조건이 추가되었는데 3차원 배열을 사용하기로했다. 음 근데 다시 생각해보면
bfs특정 조건이 추가되면 3차원 배열 사용하는걸 적극적으로 생각하는게 좋은거같다. 이에 익숙해지자
기존 bfs또한 반복문에서 방향을 서로 다르게해서 한칸씩 탐색하는 구조이다.
이번 문제를 자세히보면 방향을 정하고 이동한다. 이게 기존 bfs랑 매우 유사하다.
그래서 그 생각을 기반으로 문제를 풀어보았다 추가로 방향은 90도로만 움직일수있어 해당 부분을 유의했다.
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
