#include <bits/stdc++.h>
using namespace std;

/*AI 설명 참고한부분
문제를 처음 읽었을 때는 S,E사이의 최단거리를 구하는 문제에 재밍이라는 조건이 추가 
됐다고만 생각하였다. 또한 최단거리 문제이므로 한번 갔던 길을 다시 돌아올 일은 없다고
생각하였고 간선의 가중치 또한 1이기 때문에 기존의 BFS문제와 동일한 방식으로 접근하면 된다고 
생각하였다. 따라서 다음에 진행할 좌표의 범위 검사, 벽검사 , 레이더 지형인 경우 남은 재밍횟수 검사
를 하여 최단거리를 구하였다. 이 방식에서는 테스트케이스는 모두 통과하였지만 채점을 하였을 경우 6문제를 
통과 못한다는 결과가 나와서 문제를 다시 생각을 해보았다. 기존의 방식에서는 출발지점에서 무조건 가까운 
레이더 구역에서 재밍을 사용하는 방식으로 동작을 하였고 때문에 그 이후에 나오는 레이더 구역에서 남은 
재밍횟수가 없을 경우 무조건 우회를 하게 되는 식으로 동작을 한다는 것을 알았다. 즉, 앞선 레이더 구역은 
우회하고 나중에 나오는 레이더 구역을 통과하는 방식이 더 짧은 거리인 경우를 기존 방식으로는 탐색하지 못한다는 
사실을 알았고 이를 구현하기 위해 생각을 해보았지만 생각이 나지 않아 이 부분에서 AI의 도움을 받았다.. 
*/


// 핵심로직:
// 일반 BFS에서는 (x, y) 좌표만으로 방문 여부를 판단하지만,
// 이 문제에서는 재밍 사용 횟수에 따라 이동 가능한 경로가 달라짐.
// 따라서 (x, y, 사용한 재밍 횟수)를 하나의 상태로 정의하고
// 3차원 dist 배열을 이용해 BFS를 진행한다.

// 선택근거:
// 같은 좌표에 도착하더라도 재밍 사용 횟수가 다르면
// 이후 이동할 수 있는 경로가 달라질 수 있음.
// 따라서 좌표만으로 방문 여부를 관리하면 유효한 경로가 누락됨.
// BFS는 이동 횟수가 적은 상태부터 탐색하므로
// 도착 지점 E에 처음 도달했을 때 최소 이동 횟수를 보장함.


int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};

// dist[행][열][사용한 재밍 횟수]
int dist[102][102][11];

// BFS에서 관리할 상태
struct State {
    int x;
    int y;
    int used;
};

bool inRange(int r, int c, int nx, int ny) {
    if (nx < 0 || ny < 0 || nx >= r || ny >= c)
        return false;

    return true;
}

pair<int, int> find_start(const vector<string>& s) {
    for (int i = 0; i < s.size(); i++) {
        for (int j = 0; j < s[i].size(); j++) {
            if (s[i][j] == 'S')
                return {i, j};
        }
    }
    return {-1, -1};
}

int BFS(int i, int j, const vector<string>& s, int k) {
    int r = s.size();
    int c = s[0].size();

    queue<State> q;

    // -1은 아직 방문하지 않은 상태
    memset(dist, -1, sizeof(dist));

    // 시작 지점: 이동 횟수 0, 재밍 사용 횟수 0
    dist[i][j][0] = 0;
    q.push({i, j, 0});

    while (!q.empty()) {
        State p = q.front();
        q.pop();

        int x = p.x;
        int y = p.y;
        int used = p.used;

        // 목표 지점에 도착
        if (s[x][y] == 'E')
            return dist[x][y][used];

        // 상하좌우 탐색
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];

            // 범위를 벗어나거나 건물이라면 이동 불가
            if (!inRange(r, c, nx, ny))
                continue;

            if (s[nx][ny] == '#')
                continue;

            int next_used = used;

            // 레이더 구역 진입 시 재밍 1회 사용
            if (s[nx][ny] == 'R')
                next_used++;

            // 사용할 수 있는 재밍 횟수를 초과한 경우
            if (next_used > k)
                continue;

            // 동일한 좌표 + 동일한 재밍 사용 횟수로
            // 이미 방문한 상태라면 제외
            if (dist[nx][ny][next_used] != -1)
                continue;

            dist[nx][ny][next_used] =
                dist[x][y][used] + 1;

            q.push({nx, ny, next_used});
        }
    }

    // 도착하지 못한 경우
    return -1;
}

int solution(vector<string> field, int k) {
    pair<int, int> start = find_start(field);

    return BFS(start.first, start.second, field, k);
}