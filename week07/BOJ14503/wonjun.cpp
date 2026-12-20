#include <iostream>
#include <vector>

using namespace std;

/*
    1. 핵심 로직: 문제에서 요구하는 로봇의 이동방식을 구현하는 문제.
                 종료조건을 정의해주었으므로, 요구내용을 구현한뒤, main에서 while(isRun)만 해주면 된다
                 특별한 로직은 없다.
*/

#define MAX_N (50 + 2)



int N, M, x, y, d, cnt;
vector<vector<bool>> arr;
vector<vector<bool>> visited;

// 각각 북, 동, 남, 서
vector<pair<int, int>> dir = { {-1,0}, {0,1}, {1,0} , {0,-1} };
bool isRun = true;

typedef struct Robot {
    int rx, ry, d;

    Robot(int x, int y, int dd) { rx = x; ry = y; d = dd; }
    bool isBlocked(int dd) {
        int nx = rx + dir[dd].first;
        int ny = ry + dir[dd].second;
        return (nx < 1 || nx > N || ny < 1 || ny > M || arr[nx][ny]);
    }
    bool isCleaned(int dd) {
        if (isBlocked(dd)) return true;
        int nx = rx + dir[dd].first;
        int ny = ry + dir[dd].second;
        return visited[nx][ny];
    }
    void moveForward(void) {
        rx += dir[d].first;
        ry += dir[d].second;
    }
    void moveBackword(void) {
        rx -= dir[d].first;
        ry -= dir[d].second;
    }
    void spin(void) {
        d = (d + 3) % 4;
    }
    void Work(void) {
        if (!visited[rx][ry]) {
            visited[rx][ry] = true;
            cnt++;
            return;
        }
        for (int dd = 0; dd < 4; dd++) {
            if (isCleaned(dd)) continue;
            // 청소되지 않은 빈칸이 있는 경우
            for (int dd = 0; dd < 4; dd++) {
                spin();
                if (isCleaned(d)) continue;
                moveForward();
                return;
            }
            return;
        }

        // 모든 빈칸이 청소된 경우
        int bd = (d + 2) % 4;
        if (isBlocked(bd)) isRun = false;
        else moveBackword();
    }
};

void init(void) {
    cnt = 0;
    cin >> N >> M;
    arr.assign(N+2, vector<bool>(M+2));
    visited.assign(N+2, vector<bool>(M+2, false));
    cin >> x >> y >> d;
    int temp;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> temp;
            arr[i+1][j+1] = temp;
        }
    }
}

int main()
{
    init();
    Robot r = Robot(x+1, y+1, d);

    while (isRun) {
        r.Work();
    }
    cout << cnt;

    return 0;
}
