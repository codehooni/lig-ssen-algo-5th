/*

0. 선택근거
- 단순 구현 문제

1. 아이디어
- 현재 칸이 아직 청소되지 않은 경우, 현재 칸을 청소한다.
- 현재 칸의 주변 4칸 중 청소되지 않은 빈 칸이 없는 경우,
    - 바라보는 방향을 유지한 채로 한 칸 후진할 수 있다면 한 칸 후진하고 1번으로 돌아간다.
    - 바라보는 방향의 뒤쪽 칸이 벽이라 후진할 수 없다면 작동을 멈춘다.
- 현재 칸의 주변 4칸 중 청소되지 않은 빈 칸이 있는 경우,
    - 반시계 방향으로 90도 회전한다.
    - 바라보는 방향을 기준으로 앞쪽 칸이 청소되지 않은 빈 칸인 경우 한 칸 전진한다.
    - 1번으로 돌아간다.

2. 시간복잡도
- O(NM x max(N, M)); N, M ≤ 50

3. 자료구조
- area: vector<vector<int>> (0: dirty, 1: wall, 2: cleaned)

*/

#include <iostream>
#include <vector>
#include <array>

using namespace std;

struct RS {
    int r;
    int c;
    int d;
};

array<int, 4> DR = {-1, 0, 1, 0};
array<int, 4> DC = {0, 1, 0, -1};

bool isClean(RS& rs, vector<vector<int>>& area) {
    for(int i = 0; i < 4; i++) {
        int nd = (rs.d + i) % 4;
        int nr = rs.r + DR[nd], nc = rs.c + DC[nd];
        if(area[nr][nc] == 0) return false;
    }
    return true;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    // Input Data
    int N, M; cin >> N >> M;
    RS rs; cin >> rs.r >> rs.c >> rs.d;

    vector<vector<int>> area(N, vector<int>(M));
    for(auto& row: area) for(int& e: row) cin >> e;

    // Logic
    int cnt = 0;
    while(true) {
        if(area[rs.r][rs.c] == 0) area[rs.r][rs.c] = 2, cnt++;
        if(isClean(rs, area)) {
            rs.r -= DR[rs.d], rs.c -= DC[rs.d];
            if(area[rs.r][rs.c] == 1) break;
        }
        else {
            rs.d = rs.d == 0 ? 3 : rs.d - 1;
            int nr = rs.r + DR[rs.d], nc = rs.c + DC[rs.d];
            if(area[nr][nc] == 0) rs.r = nr, rs.c = nc;
        }
    }
    
    cout << cnt;

    return 0;
}
