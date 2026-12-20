#include <iostream>
#include <vector>

using namespace std;

/*

핵심 로직
현재 위치가 0이면 청소하고 2로 바꾼다. 주변 4칸을 검사해서 청소할 곳이 있으면
반시계 방향으로 돌다가 앞에 0이 있는 쪽으로 전진한다.
주변에 청소할 곳이 없으면 방향을 유지한 채 후진하고, 뒤가 벽이면 끝낸다.

선택 근거
처음에 bfs를 생각했고 후진하는 부분을 보고 dfs의 백트랙킹과 비슷하다고 생각했다.
문제를 다시 보니 청소기 위치랑 방향에 따라 다음에 갈 수 있는 곳이 하나로 정해진다.
그래서 문제에서 주어진 1, 2, 3번 조건대로 시뮬레이션 하기로 했다.
기존에는 visited 배열을 따로 두려고 했는데, map에서 청소한 곳을 2로 바꿔버리면 한 배열로 관리할 수 있겠더군요.
청소한 곳도 후진으로 다시 갈 수 있다는 점에 주의했다.

시간 복잡도
청소할 칸이 최대 n * m개이고 후진은 같은 방향으로 최대 max(n, m)칸 이어질 수 있다.
후진까지 넉넉하게 계산하면 O(n * m * max(n, m))이다.

AI 활용
visited 없이 map을 관리하는 방법과 방향 연산에서 도움을 받았다. 글 정리에도 도움을 받았다.

*/

int dr[4] = {-1, 0, 1, 0}; // 북,동,남,서
int dc[4] = {0, 1, 0, -1};
int n, m;
bool checkAround(const vector<vector<int>> &map, int r, int c)
{
    for (int k = 0; k < 4; k++)
    {
        int nr = r + dr[k];
        int nc = c + dc[k];
        if (nr >= n || nr < 0 || nc >= m || nc < 0)
            continue;
        if (map[nr][nc] == 0)
            return true;
    }
    return false;
}

int main(void)
{
    int cur_r, cur_c, dir;
    int result = 0;
    cin >> n >> m >> cur_r >> cur_c >> dir;
    vector<vector<int>> map(n, vector<int>(m));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> map[i][j];
        }
    }
    while (true)
    {
        // 1번 현재 칸 청소
        if (map[cur_r][cur_c] == 0)
        {
            map[cur_r][cur_c] = 2;
            result++;
            continue;
        }

        // 2번 방향을 유지하고 후진
        if (!checkAround(map, cur_r, cur_c))
        {
            int nr = cur_r - dr[dir];
            int nc = cur_c - dc[dir];
            if (nr >= n || nr < 0 || nc >= m || nc < 0)
                break;
            if (map[nr][nc] == 1)
                break;
            cur_r = nr;
            cur_c = nc;
            continue;
        }
        // 3번 반시계 방향으로 회전하며 청소할 칸 찾기
        for (int k = 0; k < 4; k++)
        {
            dir = (dir + 3) % 4;
            int nr = cur_r + dr[dir];
            int nc = cur_c + dc[dir];
            if (nr >= n || nr < 0 || nc >= m || nc < 0)
                continue;
            if (map[nr][nc] == 1 || map[nr][nc] == 2)
                continue;
            cur_r = nr;
            cur_c = nc;
            break;
        }
    }
    cout << result;
    return 0;
}
