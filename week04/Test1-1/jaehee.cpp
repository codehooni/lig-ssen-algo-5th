#include <vector>
#include <string>
#include <queue>
using namespace std;
/*
핵심로직 : 행,열,재귀사용횟수로 BFS돌림
            상하좌우 보면서 격자 밖이거나 #이면 건너뛰고, r이면 used+1,
            아니면 used로 하고, used가 k이상이거나 방문한상태면 건너뜁니다.
            새 상태의 거리는 d+1로 기록하고 큐에넣고, E를 꺼내면 거리를 반환,
            큐가 비면 -1입니다.
사용근거:E에 가장 ㄴ먼저 도착한 경로가 최소이동횟수이므로 BFS사용
        used를 가지고 다니므로 R의 방문여부를 기록할 필요도 없음.
시간복잡도 : O(n*m*k)
AI활용여부 :다른두문제 풀어본다고 손도 못대서 AI로 답 보면서 공부중입니다.


*/
int solution(vector<string> field, int k) {
    int n = field.size();
    int m = field[0].size();

    int sr = 0, sc = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (field[i][j] == 'S') {
                sr = i;
                sc = j;
            }
        }
    }

    // dist[행][열][재밍 사용 횟수] = 최소 이동 횟수, -1이면 아직 방문 안 함
    vector<vector<vector<int>>> dist(
        n, vector<vector<int>>(m, vector<int>(k + 1, -1)));

    struct State { int r, c, used; };
    queue<State> q;
    dist[sr][sc][0] = 0;
    q.push({sr, sc, 0});

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    while (!q.empty()) {
        State cur = q.front();
        q.pop();
        int d = dist[cur.r][cur.c][cur.used];

        // BFS라서 E에 처음 도착한 순간이 최소 이동 횟수입니다
        if (field[cur.r][cur.c] == 'E') return d;

        for (int dir = 0; dir < 4; dir++) {
            int nr = cur.r + dr[dir];
            int nc = cur.c + dc[dir];
            if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
            if (field[nr][nc] == '#') continue;

            int nused = cur.used + (field[nr][nc] == 'R' ? 1 : 0);
            if (nused > k) continue;
            if (dist[nr][nc][nused] != -1) continue;

            dist[nr][nc][nused] = d + 1;
            q.push({nr, nc, nused});
        }
    }
    return -1;
}