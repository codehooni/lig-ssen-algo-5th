#include <iostream>
#include <algorithm>
#include <vector>
#include <iostream>
#include <queue>

using namespace std;

/*
GO K, turn (l/r)
K = 1 ~3, turn = 2번까지 하면 모든 방향 가능

bfs 탐색으로 각 지점-방향을 기록하면 된다
즉 n*m 크기 보드의 4개 방향별로 도착 최소기록을 하는 방식

계속 안풀려서 결국 AI를 썼는데, 로봇 방향의 기록방식과 회전방식이 다른게 문제였습니다.
문제에서 제공하는 방향의 기록 방식은 [동,서,남,북]인데 회전을 위해서는 [동,남,서,북]을 사용해야합니다.
=> dirMap을 사용하여 초기값을 받을 때만 동서남북을 사용

시간복잡도: O(N*M)
*/
#define MAX_N (100 + 2)
#define INF 0xffffff
int n, m;
vector<vector<int>> arr(MAX_N, vector<int>(MAX_N, 0));

vector<pair<int, int>> dxy = { { 0,1 },{ 1,0 },{ 0,-1 },{ -1,0 } };
int dirMap[5] = { 0, 0, 2, 1, 3 };

bool isOut(int x, int y) { return (x < 1) || (x > n) || (y < 1) || (y > m) || (arr[x][y] == 1);}

struct Robot {
    int dir, cnt;
    int x, y;
    bool moveRobot(int g) {
        int mx = x;
        int my = y;
        for (int i = 1; i <= g; i++) {
            mx += dxy[dir].first;
            my += dxy[dir].second;
            if (isOut(mx, my)) return false;
        }
        x = mx;
        y = my;
        cnt++;
        return true;
    }
    Robot turnR() {
        return { (dir + 1) % 4, cnt + 1, x, y};
    }
    Robot turnL(){
        return { (dir + 3) % 4, cnt + 1, x, y };
    }
    bool operator == (const Robot& other) const {
        return (dir == other.dir && x == other.x && y == other.y);
    }
};

Robot getRobot() {
    Robot r;
    int tempDir;
    cin >> r.x >> r.y >> tempDir;
    r.dir = dirMap[tempDir];
    r.cnt = 0;
    return r;
}

Robot sr, er;
// 도착여부 확인
int maxCnt = INF;
// bfs: [n][m][4]
vector<vector<vector<int>>> bfs(MAX_N, vector<vector<int>>(MAX_N, vector<int>(4, maxCnt)));
queue<Robot> rqueue;
bool isArrive(Robot s) {
    return (s == er);
}

void enqueue(const Robot& r) {
    if (r.cnt >= maxCnt) return;
    if (r.cnt >= bfs[r.x][r.y][r.dir]) return;
    bfs[r.x][r.y][r.dir] = r.cnt;
    rqueue.push(r);
}
void solveMaze() {
    while (!rqueue.empty()) {
        Robot rr = rqueue.front();
        rqueue.pop();
        int rcnt = rr.cnt;
        // rqueue 방문처리
        //cout << rr.x << ", " << rr.y << ", " << rr.dir << ": cnt=" << rcnt << endl;
        // 이미 최소 도달 방법을 초과한 경우 return
        if (bfs[rr.x][rr.y][rr.dir] < rcnt || maxCnt <= rcnt) continue;

        // 도착한경우 최소명령 갱신
        if (isArrive(rr)) {
            maxCnt = min(maxCnt, rcnt);
            continue;
        }

        //Go 1 ~ 3
        if (rr.cnt < maxCnt - 1) {
            for (int g = 1; g <= 3; g++) {
                Robot gr = rr;
                if (!gr.moveRobot(g)) break;
                enqueue(gr);
            }
            // TurnL, TurnR
            enqueue(rr.turnL());
            enqueue(rr.turnR());
        }
    }
}


int main()
{
    if (!(cin >> n >> m)) return 0;
    
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin >> arr[i][j];
        }
    }

    sr = getRobot();
    er = getRobot();
    bfs[sr.x][sr.y][sr.dir] = 0;
    rqueue.push(sr);

    solveMaze();

    //for (int v = 0; v < 4; v++) {
    //    for (int i = 1; i <= n; i++) {
    //        for (int j = 1; j <= m; j++) {
    //            cout << ((bfs[i][j][v] > maxCnt) ? 0 : bfs[i][j][v]) << " ";
    //        }
    //        cout << endl;
    //    }
    //    cout << endl;
    //}
    cout << ((maxCnt == INF) ? -1 : maxCnt);
    return 0;
}
