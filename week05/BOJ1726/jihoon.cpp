/*

0. 선택근거
- 단순 구현 문제
AI 사용 
- tuple에 cin으로 값을 받는 방법 질문 → get<i>(t) 사용
- 오답 원인을 질문해 아래 내용을 수정했다.
    - main에서 return k → cout << k로 출력
    - 명령 횟수 k를 1이 아닌 0부터 시작
    - 명령 1에서 벽을 만나면 continue가 아니라 break
      (벽을 뛰어넘으면 안 됨, 방문한 칸은 continue로 통과 가능)
    - 격자 밖(-1) 검사 누락 → map[nr][nc] != 0이면 break
    - 시작 상태의 visited를 0이 아닌 1로 표시
- BFS에서는 k를 비교할 필요 없이 방문 여부만 보면 된다는 점,
  시간복잡도 V, E 계산을 도움받았다.

1. 아이디어
- 최소 명령 횟수이므로 상태 (r, c, d)로 BFS
- 명령 1: 현재 방향으로 1~3칸, 벽이나 격자 밖을 만나면 그 뒤로는 못 감
- 명령 2: 좌/우 90도 회전
- BFS는 먼저 도달한 게 최소이므로 방문한 상태는 건너뜀

2. 시간복잡도
- V = N × M × 4 ≤ 40,000
- E ≤ 5V = 200,000
- O(V + E)

3. 자료구조
- map: vector<vector<int>> (테두리 -1)
- visited: vector<vector<vector<int>>> [r][c][d]
- q: queue<tuple<int, int, int, int>> // r, c, d, k

*/


#include <iostream>
#include <vector>
#include <tuple>
#include <queue>

using namespace std;

int D[5][2] = {{/*사용x*/}, {0, 1}, {0, -1}, {1, 0}, {-1, 0}};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 값 받기
    int N, M;
    cin >> N >> M;

    vector<vector<int>> map(N + 2, vector<int>(M + 2, -1));
    vector<vector<vector<int>>> visited(N + 2, vector<vector<int>>(M + 2, vector<int>(4 + 1, 0)));
    
    for(int r = 1; r <= N; r++)
        for(int c = 1; c <= M; c++)
            cin >> map[r][c];

    tuple<int, int, int> s, e;
    cin >> get<0>(s) >> get<1>(s) >> get<2>(s);
    cin >> get<0>(e) >> get<1>(e) >> get<2>(e);

    // logic
    queue<tuple<int, int, int, int>> q;
    q.push({get<0>(s), get<1>(s), get<2>(s), 0});
    visited[get<0>(s)][get<1>(s)][get<2>(s)] = 1;

    while(!q.empty()) {
        auto [cr, cc, cd, k] = q.front(); q.pop();

        if(e == tie(cr, cc, cd)) {
            cout << k;
            return 0;
        }

        // Command 1
        for(int i = 1; i <= 3; i++) {
            int nr = cr + D[cd][0] * i, nc = cc + D[cd][1] * i;

            if(map[nr][nc] != 0) break;
            if(visited[nr][nc][cd]) continue;

            visited[nr][nc][cd] = k + 1;
            q.push({nr, nc, cd, k + 1});
        }

        // Command 2
        for(int i = 1; i <= 2; i++) {
            int nd = (2 - (cd / 3) * 2) + i;
            if(visited[cr][cc][nd]) continue;

            visited[cr][cc][nd] = k + 1;
            q.push({cr, cc, nd, visited[cr][cc][nd]});
        }
    }

    return 0;
}
