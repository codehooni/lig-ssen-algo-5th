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

// 1: 기존 풀이, 2: 수정버전 (OOP), 3: 수정버전 (최적)
#define VERSION 3

#if VERSION == 2

// 수정버전 (OOP)

#include <iostream>
#include <vector>
#include <array>

using namespace std;

class Pos {
private:
    int r, c;
public:
    constexpr Pos() : r(0), c(0) {}
    constexpr Pos(int r, int c) : r(r), c(c) {}

    Pos operator+(const Pos& o) const { return {r + o.r, c + o.c}; }
    bool operator==(const Pos& o) const { return r == o.r && c == o.c; }
    friend istream& operator>>(istream& is, Pos& p) { return is >> p.r >> p.c; }

    int getR() const { return r; }
    int getC() const { return c; }
    array<Pos, 4> allDir() const;
};

constexpr Pos dirs[] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

array<Pos, 4> Pos::allDir() const {
    array<Pos, 4> ret;
    for(int i = 0; i < 4; i++) ret[i] = *this + dirs[i];
    return ret;
}

class Robot {
private:
    Pos pos;
    int dir; // 0: 상, 1: 우, 2: 하, 3: 좌

public:
    friend istream& operator>>(istream& is, Robot& rb) { return is >> rb.pos >> rb.dir; }

    void turnLeft()  { dir = (dir + 3) % 4; }

    Pos here()  const { return pos; }
    Pos front() const { return pos + dirs[dir]; }
    Pos back()  const { return pos + dirs[(dir + 2) % 4]; }
    void go()      { pos = front(); }
    void reverse() { pos = back(); }

    int getR() const { return pos.getR(); }
    int getC() const { return pos.getC(); }
    int getD() const { return dir; }
};

class Area {
private:
    int N;
    int M;
    vector<vector<int>> matrix;

public:
    friend istream& operator>>(istream& is, Area& a) { return is >> a.N >> a.M; }
    void init() { 
        matrix.resize(N, vector<int>(M)); 
        for(auto& row: matrix) for(int& e: row) cin >> e;
    }
    bool isCleanHere(const Pos& p) const { return matrix[p.getR()][p.getC()] == 2; }
    void setClean(const Pos& p) { matrix[p.getR()][p.getC()] = 2; }
    bool isCleanAround(const Pos& p) const {
        for(const auto& next : p.allDir())
            if(matrix[next.getR()][next.getC()] == 0) return false;
        return true;
    }
    bool isImpossible(const Pos& p) const { return matrix[p.getR()][p.getC()] == 1; }
    bool canGo(const Pos& p) const { return matrix[p.getR()][p.getC()] == 0; }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    // Input Data
    Area area; cin >> area; 
    Robot rb; cin >> rb;
    area.init();
    
    // Logic
    int cnt = 0;
    while(true) {
        if(!area.isCleanHere(rb.here())) area.setClean(rb.here()), cnt++;
        if(area.isCleanAround(rb.here())) {
            rb.reverse();
            if(area.isImpossible(rb.here())) break;
        }
        else {
            rb.turnLeft();
            if(area.canGo(rb.front())) rb.go();
        }
    }
    
    cout << cnt;

    return 0;
}

#elif VERSION == 3

// 수정버전 (최적)
#include <iostream>
#include <vector>
#include <tuple>

constexpr std::pair<int, int> D[] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

struct Robot {
    int r, c, d;

    void turnLeft() { d = (d + 3) % 4; }
    void move(int k) { r += D[d].first * k, c += D[d].second * k; } // 1: 전진, -1: 후진
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // Input Data
    int N, M; std::cin >> N >> M;
    Robot rb; std::cin >> rb.r >> rb.c >> rb.d;

    std::vector<std::vector<int>> area(N, std::vector<int>(M));
    for(auto& row: area) for(int& e: row) std::cin >> e;

    // Logic
    int cnt = 0;
    while(area[rb.r][rb.c] != 1) {
        if(area[rb.r][rb.c] == 0) area[rb.r][rb.c] = 2, cnt++;

        bool moved = false; int k = 4;
        while(k-- && !moved) {
            rb.turnLeft();
            if(area[rb.r + D[rb.d].first][rb.c + D[rb.d].second] == 0) rb.move(1), moved = true;
        }
        if(!moved) rb.move(-1);
    }

    std::cout << cnt;

    return 0;
}

#elif VERSION == 1

// 기존 풀이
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

#endif