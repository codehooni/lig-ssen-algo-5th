#include <string>
#include <vector>
#include <queue>
#include <tuple>
using namespace std;

/*
1. 핵심 로직: S부터 인접 칸들을 BFS로 순회한다
2. 로직 근거: 이동시 남은 재밍 횟수도 고려해야하므로, dist[r][c]에서 남은 재밍 횟수에 따른 최소 이동 거리를 저장해야한다
시간복잡도: S탐색(n * m), 큐 탐색 (n * m * k) => (n * m * k)
*/

int solution(vector<string> field, int k) {
    int n = field.size();
    int m = field[0].size();

    // S 탐색
    int sr = 0, sc = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (field[i][j] == 'S') { sr = i; sc = j; }
        }
    }

    // dist[r][c][u] : (r,c)에 재밍 u회를 사용한 채 도달하는 최소 이동 횟수
    vector<vector<vector<int>>> dist(n, vector<vector<int>>(m, vector<int>(k + 1, -1)));

    queue<tuple<int, int, int>> q;
    dist[sr][sc][0] = 0;
    q.push({sr, sc, 0});

    const pair<int>dir[4] = {{-1,0}, {1,0}, {0,-1}, {0,1}};
  
    while (!q.empty()) {
        auto [r, c, u] = q.front();
        q.pop();

        if (field[r][c] == 'E') return dist[r][c][u];
        // q의 요소에서 네 방향으로 탐색
        for (int d = 0; d < 4; d++) {
            int nr = r + dir[d].first;
            int nc = c + dir[d].second;
            if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
            if (field[nr][nc] == '#') continue;

            // 재밍 처리 후 큐 삽입
            int nu = u + (field[nr][nc] == 'R' ? 1 : 0);
            if (nu > k) continue;
            // 중복순회 방지 => BFS이므로 처음 도달한 것이 최소거리를 보장
            if (dist[nr][nc][nu] != -1) continue;

            dist[nr][nc][nu] = dist[r][c][u] + 1;
            q.push({nr, nc, nu});
        }
    }
  
    return -1;
}
