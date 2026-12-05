#include <iostream>
#include <vector>
#include <fstream>
#include <queue>
#include <cmath>

#define MAX_N (100 + 2)
#define MAX_M (100 + 2)

using namespace std;

/*
 1. 핵심 로직 : 좌표 + 상태를 방문 배열에 담고, BFS의 큐에 넣는 State에 누적 명령 수를 넣어서 도달할 때까지 걸리는 명령 수를 개산했다.
 2. 선택 근거
    1) 알고리즘 : 좌표이고, 상태가 있는 문제이고, '최소' 명령 수를 구하는 것이기 때문에 BFS로 접근했다.
    2) 자료구조 : BFS는 너비 우선으로 탐색하게 되는데, 각 노드를 방문하면서 서브 노드를 대기 큐에 담는 방식으로 구현할 수 있으므로 queue 자료구조를 사용했다.
                 또한, 가로 세로가 100이므로 방문 표시는 정적인 배열로 선언했다.
 3. 시간 복잡도 : O(M * N) -> BFS의 시간 복잡도는 보통 (상태수) X (상태 하나에서 나가는 간선 수) 이므로
*/

/*
1. 로봇은 바라보는 방향으로 궤도를 따라 움직임.
2. 동서남북 가운데 하나
Go k: k만큼 바라보고 있는 방향으로 움직
Tur dir: 왼쪽 혹은 오른쪽으로 90도 회전

이 문제는 빼박 BFS 문제입니다.
왜냐하면 최단 명령 문제이기 때문이다. 근데, 아마 좌표말고 상태가 필요할 것이다.

힌트를 받아서 풂

힌트 1: 상태가 좌표만으로는 부족해요

주석에 "좌표 말고 상태가 필요할 것"이라고 적어두셨는데, 코드에서는 visited[r][c]처럼 좌표만 쓰고 있어요.

같은 칸이라도 동쪽을 보고 있을 때와 북쪽을 보고 있을 때는 남은 명령 수가 달라요. 그러니 방문 체크는 (r, c, dir) 단위로 해야 해요.

→ visited[MAX_M][MAX_N][5]

힌트 2: 명령 하나의 비용을 1로 맞추세요

지금은 "회전하면서 한 칸 이동"을 하나로 묶어서 비용을 +2나 +3으로 더하고 있어요. 그러면 간선마다 비용이 달라져서 일반 BFS로는 최단거리가 보장되지 않아요. 큐에서 먼저 나온 상태가 최솟값이라는 BFS의 전제가 깨지기 때문이에요.

그래서 한 상태 (r, c, dir)에서 만들 수 있는 다음 상태를 모두 비용 1인 명령 하나로 정의하세요.

Go 1, Go 2, Go 3 → 방향은 그대로, 위치만 바뀜
Turn left, Turn right → 위치는 그대로, 방향만 바뀜

이렇게 하면 180도 회전(비용 2) 같은 경우는 BFS가 알아서 처리해 줘요.

힌트 3: Go k는 한 번에 최대 3칸이에요

지금 코드는 한 칸씩만 움직여서, 3칸 직진도 명령 3번으로 세고 있어요. 실제로는 1~3칸 이동이 전부 명령 1번이에요.

주의할 점이 하나 있어요. 가는 길에 벽(1)이 있으면 그 뒤로는 갈 수 없어요. 벽을 뛰어넘지 못하니까 continue가 아니라 break를 써야 해요. 반대로 이미 방문한 칸은 "건너뛰고 더 멀리" 가도 괜찮아요. 이건 continue예요.

힌트 4: 방향 번호와 좌회전/우회전 매핑

문제의 방향 번호는 1=동, 2=서, 3=남, 4=북이라서 시계방향 순서가 아니에요. 각 방향에서 왼쪽/오른쪽으로 돌았을 때 몇 번이 되는지 표로 직접 만들어 두면 편해요.

예를 들면 동(1)에서 왼쪽으로 돌면 북(4)이 돼요. 나머지는 직접 채워보세요.

힌트 5: 종료 조건
도착 판정은 이웃 칸을 만들 때가 아니라, 큐에서 꺼낸 상태가 (e.r, e.c, e.dir)와 같을 때 하면 깔끔해요.
그렇게 하면 시작 상태가 곧 도착 상태인 경우(답 0)도 자연스럽게 처리돼요.
*/

// 좌표와 방문 배열
int graph[MAX_M][MAX_N];
bool visited[MAX_M][MAX_N][5] = { 0 };

int M, N;

// 동서남북
int dr[5] = {0, 0, 0, 1, -1};
int dc[5] = {0, 1, -1, 0, 0};

// 현재의 위치 및 회전 상태, 명령 횟수를 표현하기 위한 구조체
struct State
{
    int r;
    int c;
    int dir;
    int cnt;
};

// 시작 상태와 종료 상태
State s_state = {0, 0, 0, 0};
State e_state = {0, 0, 0, 0};

void InputData(void)
{
    cin >> M >> N;

    for (int i = 1; i <= M; ++i)
    {
        for (int j = 1; j <= N; ++j)
        {
            cin >> graph[i][j];
        }
    }

    cin >> s_state.r >> s_state.c >> s_state.dir;
    cin >> e_state.r >> e_state.c >> e_state.dir;
}

int Bfs(void)
{
    queue<State> q;
    q.push(s_state);

    while(!q.empty())
    {
        State curr = q.front();
        q.pop();

        // cout << "r: " << curr.r << ", c: " << curr.c << ", dir: " << curr.dir << ", cnt: " << curr.cnt << '\n';
        // 목표 지점 및 상태에 도달했으면 리턴
        if (e_state.r == curr.r && e_state.c == curr.c && e_state.dir == curr.dir) return curr.cnt;
        if (visited[curr.r][curr.c][curr.dir]) continue;
        visited[curr.r][curr.c][curr.dir] = true;

        int len_r = dr[curr.dir];
        int len_c = dc[curr.dir];

        // Go1
        if (curr.r + len_r <= M && curr.r + len_r >= 1 && curr.c + len_c <= N && curr.c + len_c >= 1 && !graph[curr.r + len_r][curr.c + len_c])
        {
            q.push({curr.r + len_r, curr.c + len_c, curr.dir, curr.cnt + 1});
            if (curr.r + 2 * len_r <= M && curr.r + 2 * len_r >= 1 && curr.c + 2 * len_c <= N && curr.c + 2 * len_c >= 1 && !graph[curr.r + 2 * len_r][curr.c + 2 * len_c])
            {
                // Go2
                q.push({curr.r + 2 * len_r, curr.c + 2 * len_c, curr.dir, curr.cnt + 1});
                if (curr.r + 3 * len_r <= M && curr.r + 3 * len_r >= 1 && curr.c + 3 * len_c <= N && curr.c + 3 * len_c >= 1 && !graph[curr.r + 3 * len_r][curr.c + 3 * len_c])
                {
                    // Go3
                    q.push({curr.r + 3 * len_r, curr.c + 3 * len_c, curr.dir, curr.cnt + 1});
                }
            }
        }
        // Turn Left
        switch(curr.dir)
        {
            case 1:
                q.push({curr.r, curr.c, 4, curr.cnt + 1});
                break;
            case 2:
                q.push({curr.r, curr.c, 3, curr.cnt + 1});
                break;
            case 3:
                q.push({curr.r, curr.c, 1, curr.cnt + 1});
                break;
            case 4:
                q.push({curr.r, curr.c, 2, curr.cnt + 1});
                break;
        }
        // Turn Right
        switch(curr.dir)
        {
            case 1:
                q.push({curr.r, curr.c, 3, curr.cnt + 1});
                break;
            case 2:
                q.push({curr.r, curr.c, 4, curr.cnt + 1});
                break;
            case 3:
                q.push({curr.r, curr.c, 2, curr.cnt + 1});
                break;
            case 4:
                q.push({curr.r, curr.c, 1, curr.cnt + 1});
                break;
        }
    }

    return 0;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);

    // static ifstream fin("input.txt");
    // cin.rdbuf(fin.rdbuf());

    InputData();

    cout << Bfs();

    return 0;
}