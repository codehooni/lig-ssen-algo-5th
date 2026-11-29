/*

0. 선택근거
- 이동 비용이 모두 1이라 BFS로 최단 거리를 구할 수 있다.
- 같은 칸이라도 재밍 사용 횟수에 따라 이후 갈 수 있는 길이 달라서
  (r, c, 사용한 재밍 수)를 하나의 상태로 본다.
- 처음에는 2차원 visited로 BFS를 짜고, R 칸은 k가 남아 있으면 지나가게 했다.
    - 하지만 k를 줄이지 않아서 레이더 칸을 몇 개든 통과했다.
    - k를 줄이더라도 모든 경로가 k 하나를 같이 쓰게 되는 문제가 있었다.
- 그래서 AI에게 도움을 받아 재밍 횟수를 경로마다 따로 관리해야 한다는 것을 알게 되었다.
    - 2차원 visited면 재밍을 먼저 써서 빨리 도착한 경로가 칸을 차지해서,
      재밍을 아끼며 늦게 도착한 경로가 버려진다.
    - 지도를 재밍 사용 횟수별로 k + 1층 쌓았다고 생각하면 된다는 것을 배웠다.

1. 아이디어
- S를 찾아 (sr, sc, 0)에서 BFS를 시작한다.
- R 칸에 들어갈 때마다 재밍 수를 1 늘리고, k를 넘으면 가지 않는다.
- E에 처음 도착한 순간의 거리가 최소 이동 횟수다.

2. 시간복잡도
- O(NMK) : N, M ⩽ 100, K ⩽ 10 → 상태 최대 약 11만 개

3. 자료구조
- dist: 3D int (dist[r][c][j] = 재밍 j번 쓰고 (r, c)에 도착한 최소 이동 횟수, -1은 미방문)
- q: queue<tuple<int, int, int>>

*/

#include <vector>
#include <string>
#include <queue>
#include <tuple>
#include <algorithm>

using namespace std;

int D[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

bool inRange(int r, int c, int m, int n) {return (0 <= r && r < m && 0 <= c && c < n);}

int solution(vector<string> field, int k) {

    int m = field.size(), n = field[0].size();
    vector<vector<vector<int>>> dist(m, vector<vector<int>>(n, vector<int>(k + 1, -1)));
    int sr, sc;

    for(int r = 0; r < m; r++)
        for(int c = 0; c < n; c++)
            if(field[r][c] == 'S')
                {sr = r; sc = c;}

    queue<tuple<int ,int, int>> q;
    q.push({sr, sc, 0});
    dist[sr][sc][0] = 0;

    while(!q.empty()) {
        auto [cr, cc, used] = q.front();
        q.pop();

        for(int d = 0; d < 4; d++) {
            int nr = cr + D[d][0], nc = cc + D[d][1];

            if(!inRange(nr, nc, m, n) || field[nr][nc] == '#') continue;

            int nu = used + (field[nr][nc] == 'R' ? 1 : 0);
            if(nu > k || dist[nr][nc][nu] != -1) continue;

            dist[nr][nc][nu] = dist[cr][cc][used] + 1;
            if(field[nr][nc] == 'E') return dist[nr][nc][nu];
            q.push({nr, nc, nu}); 
        }
    }

    return -1;
}
