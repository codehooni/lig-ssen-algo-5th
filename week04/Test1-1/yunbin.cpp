#include <string>
#include <vector>
#include <queue>
#include <iostream>
using namespace std;

/*

핵심 로직
BFS로 최단 거리를 보장하는 탐색 방법을 사용한다.
방문할 때는 해당 칸에 도착했을 때 남은 재밍 횟수의 최댓값을 기록한다.
최종 결과로는 목표 지점에 처음 도착한 노드의 이동 횟수를 반환한다.

선택 근거
문제를 풀 때만 해도 BFS와 3차원 배열이 떠올랐다.
보통 이런 문제를 풀 때 어느 지점을 지나는 데 조건이 걸리면 3차원 배열을 사용하는 풀이가
정답인 경우가 있어서다. 이 부분에 대해서 생각해 봤는데,
BFS는 해당 맵에서 최단 거리를 보장한다. 즉, 특정 조건이 있다면 같은 맵을 조건에 따라
여러 장으로 나눠서 표현할 수 있는 게 아닌가 싶어서 3차원 배열을 떠올렸다.
하지만 생각만 날 뿐, 또 구현하는 건 다른 영역이기에 아무래도 2차원 배열로 풀고 싶은 마음이 강했다.
다음부터는 3차원 배열을 사용해야지...

아무튼 지금 로직은 2차원 배열을 쓴다! 2차원 배열로 최단 거리를 찾는 BFS를 구상해 봤다.
결국 남은 재밍 횟수를 기록해야 한다는 건데... 처음에는 visited 배열에 이동 횟수를 기록했지만,
이놈은 재밍을 더 적게 쓰고 같은 칸에 도착한 경로를 놓칠 수 있었다. 그러다 보니 응?
결국 남은 재밍 횟수를 visited에 기록해 버리면, 같은 칸에 다시 와도 남은 횟수가 더 많을 때만
탐색할 수 있는 게 아닌가!! 하는 생각으로 구현을 진행했다.

AI 활용
글 정리에 도움을 받았고, 3차원 배열 구현을 좀 봤습니다.


실패 사유
로직 오류. 방문 처리에서 이동 횟수만 저장해 버림. 같은 칸에 재밍 횟수를 더 많이 남기고
도착하는 경우를 제대로 고려하지 못했다.
*/

int visited[100][100];

int dr[4] = {0, 0, -1, 1};
int dc[4] = {-1, 1, 0, 0};

typedef struct Node
{
    int r, c, ko, dist;
} node;

int solution(vector<string> field, int ko)
{
    int countk = 0;
    int answer = -1;

    queue<Node> que;

    // 해당 반복문은 초기화 로직이다 따로 함수로 빼도될듯
    for (int i = 0; i < field.size(); i++)
    {
        for (int j = 0; j < field[0].length(); j++)
        {
            if (field[i][j] == 'S')
            {
                Node nod;
                nod.r = i;
                nod.c = j;
                nod.ko = ko;
                nod.dist = 0;
                visited[i][j] = ko;
                que.push(nod);
                continue;
            }
            visited[i][j] = -1;
        }
    }

    // bfs 로직
    while (!que.empty())
    {
        node cur = que.front();
        que.pop();
        if (field[cur.r][cur.c] == 'E')
        {
            return cur.dist;
        }

        for (int k = 0; k < 4; k++)
        {
            int nr = cur.r + dr[k];
            int nc = cur.c + dc[k];
            if (nr < 0 || nr >= field.size() || nc < 0 || nc >= field[0].length())
                continue;
            if (field[nr][nc] == '#')
                continue;

            int next_ko = cur.ko - (field[nr][nc] == 'R' ? 1 : 0);

            if (next_ko < 0 || visited[nr][nc] >= next_ko)
                continue;

            visited[nr][nc] = next_ko;
            que.push({nr, nc, next_ko, cur.dist + 1});
        }
    }

    return -1;
}
