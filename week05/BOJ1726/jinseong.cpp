#include <iostream>
#include <sstream>
#include <deque>

using namespace std;

/*
    시간 복잡도: O(MN) (방향, 명령은 상수라 제외함)
    접근 방식: BFS로 각 지점마다 명령을 수행하고 카운팅하며 도착 지점의 최소 카운트를 찾으면 된다고 생각
    선택 근거: 시작 지점에서 도착 지점까지 명령 횟수가 일정 가중치로 증가하기 때문에 BFS가 적합하다고 판단 
    핵심 로직:
        1. 방향을 고려하기 위해 3차원 방문 배열을 활용
        2. BFS로 각 지점마다 5가지 연산을 실행하고 연산 횟수를 누적하며 목표 지점의 최소 연산 횟수를 구함
*/

#define MAX_M 100
#define MAX_N 100
#define DIR 4
#define RIGHT 1
#define LEFT 3

struct Robot {
    int y;
    int x;
    int d;
};

// e -> rs = +1, ln = +3
// n -> re = +1, lw = +3
// s -> rw = +1, le = +3
// w -> rn = +1, ls = +3
// E W S N -> N E S W 순서로 인덱스 매핑(N=0, E=1, S=2, W=3)
const int dIdx[] = { -1, 1, 3, 2, 0 }; 
const int dy[] = { -1, 0, 1, 0 };
const int dx[] = { 0, 1, 0, -1 };
int M, N;
int graph[MAX_M + 6][MAX_N + 6]; // 외곽 검사를 하지 않기 위해 상하좌우 3씩 패딩 추가
int visited[MAX_M + 6][MAX_N + 6][DIR];
Robot s, e;

void input_data() {
    int num;
    string temp;

    cin >> M >> N;
    int flush = getchar();
    fill(&graph[0][0], &graph[MAX_M + 5][MAX_N + 6], 1); // 패딩 영역 이동 불가 지역으로 변경

    for (int i = 3; i < M + 3; i++) {
        int j = 3;
        getline(cin, temp);
        stringstream ss(temp);
        while(ss >> num) graph[i][j++] = num;
    }

    int y, x, d;
    cin >> y >> x >> d;
    s = { y + 2, x + 2, dIdx[d] }; // 좌표 변환 및 방향 인덱스로 변환
    cin >> y >> x >> d;
    e = { y + 2, x + 2, dIdx[d] };
}

int bfs() {
    deque<Robot> q = { s };
    visited[s.y][s.x][s.d] = 1;
    int y, x, d;
    
    while (!q.empty()) {
        Robot cur = q.front();
        q.pop_front();
        y = cur.y;
        x = cur.x;
        d = cur.d;

        if (y == e.y && x == e.x && d == e.d) return visited[y][x][d] - 1;

        // Go k(k = 1 ~ 3)
        for (int i = 1; i <= 3; i++) {
            int ny = y + i * dy[d];
            int nx = x + i * dx[d];
            if (graph[ny][nx]) break; // 경로가 막혀있으면 중단
            if (visited[ny][nx][d]) continue;
            visited[ny][nx][d] = visited[y][x][d] + 1;
            q.push_back({ ny, nx, d });
        }

        // Turn Right or Left
        for (auto turn : { RIGHT, LEFT }) {
            int nd = (d + turn) % 4;
            if (visited[y][x][nd]) continue;
            visited[y][x][nd] = visited[y][x][d] + 1;
            q.push_back({ y, x, nd });
        }
    }
    
    return -1;
}

int main() {
    input_data();
    cout << bfs() << endl;
    return 0;
}