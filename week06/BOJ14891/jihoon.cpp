/*

0. 선택근거:
- 단순 구현 문제이다.

AI 활용:
구현은 모두 완료하고 통과까지 받았다. 
최적화 부분에서 다음과 같은 부분을 도움 받았다.
- constexpr 사용
- myCog, nextCog 변수 사용
- pow대신 (1 << i) 사용
- 검사 범위 next >= WHEEL_COUNT 추가 (버그 수정 테케는 통과)

1. 아이디어:
- 단순 구현 문제
- 특별히 주변에 톱니바퀴도 돌려야할 경우를 찾을 때 DFS를 이용해서 찾았다.
- 회전 전 상태에서 양옆으로 전파 여부와 방향을 먼저 정하고, 한 번에 회전

2. 시간복잡도:
- O(K * 4 * 8), K ⩽ 100 사실상 상수

3. 자료구조:
- C: vector<Cogwheel>; Cogwheel(cog: array<int, 8>)
- O: vector<Operation>; Operation(need: bool, isCW: bool)
- score: int

*/

#include <iostream>
#include <array>
#include <vector>
#include <string>

using namespace std;

// Define
constexpr int WHEEL_COUNT = 4;
constexpr int COG_COUNT = 8;

// Structs
struct Cogwheel {
    array<int, COG_COUNT> cog;
};

struct Operation {
    bool need;
    bool isCW;
};

// Variables
vector<Cogwheel> C(WHEEL_COUNT);
vector<Operation> O(WHEEL_COUNT);

// Functions
void turnCogWheel(int n, bool isCW) {
    Cogwheel & wheel = C[n];
    
    if(isCW) {
        int rem = wheel.cog[0];
        for(int i = COG_COUNT; i > 1; i--) wheel.cog[i % COG_COUNT] = wheel.cog[(i - 1) % COG_COUNT];
        wheel.cog[1] = rem;
    } else {
        int rem = wheel.cog[0];
        for(int i = 0; i < COG_COUNT - 1; i++) wheel.cog[i % COG_COUNT] = wheel.cog[(i + 1) % COG_COUNT];
        wheel.cog[COG_COUNT - 1] = rem;
    }
}

void dfs(int n, bool isCW, int isDone) {
    Cogwheel & wheel = C[n];

    for(int i : {-1, 1}) {
        int next = n + i;
        if(next < 0 || next >= WHEEL_COUNT || isDone & (1 << next)) continue;

        int myCog = (i == 1) ? 2 : 6;
        int nextCog = (i == 1) ? 6 : 2;
        if(wheel.cog[myCog] != C[next].cog[nextCog]) {
            O[next].need = true;
            O[next].isCW = !isCW;
            dfs(next, !isCW, isDone | (1 << next));
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for(auto& wheel: C) {
        string nums; 
        cin >> nums;
        for(int i = 0; i < COG_COUNT; i++) wheel.cog[i] = nums[i] - '0';
    }

    int repeatCount;
    cin >> repeatCount;

    for(int i = 0; i < repeatCount; i++) {
        int wheelNum, dir;
        cin >> wheelNum >> dir;

        // 회전
        for(int j = 0; j < WHEEL_COUNT; j++) O[j].need = false;
        dfs(wheelNum - 1, dir == 1, 1 << (wheelNum - 1));
        turnCogWheel(wheelNum - 1, dir == 1);
        for(int j = 0; j < WHEEL_COUNT; j++) if(O[j].need) turnCogWheel(j, O[j].isCW);
    }

    // 점수 계산 // N: 0 S: 1
    int score = 0;
    for(int i = 0; i < WHEEL_COUNT; i++)
        if(C[i].cog[0] == 1)
            score += (1 << i);
    
    cout << score;

    return 0;
}
