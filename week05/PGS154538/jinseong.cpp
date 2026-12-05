#include <string>
#include <vector>
#include <deque>
#include <tuple>
#include <algorithm>

using namespace std;

/*
    풀이 1. BFS
    시간 복잡도: O(N)
    접근 방식: 연산 횟수를 일정한 가중치로 보고 BFS로 각 숫자에서 3가지 연산을 반복하면 되겠다고 생각함
    선택 근거: 연산 실행마다 횟수를 1씩 증가시키며 목표 숫자를 찾으면 되므로 BFS가 적합하다고 판단함
    핵심 로직: BFS를 이용해 시작 숫자부터 3가지 연산을 반복하며 연산 횟수를 누적하고 목표 숫자가 나오면 횟수를 반환
*/

int bfs(int x, int y, int n) {
    if (x == y) return 0;

    vector<int> cnts(y + 1, 0);
    deque<pair<int, int>> q = { { x, 0 } };
    int cur, cnt;
    
    while (!q.empty()) {
        tie(cur, cnt) = q.front();
        q.pop_front();
        
        for (auto next : { cur + n, cur * 2, cur * 3 }) {
            if (next > y || cnts[next]) continue;
            if (next == y) return cnt + 1;
            cnts[next] = cnt + 1;
            q.push_back({ next, cnt + 1 });
        }
    }

    return -1;
}

/*
    풀이 2. DP
    시간 복잡도: O(N)
    접근 방식: "다음 숫자 연산 횟수 = 이전 숫자 연산 횟수 + 1"이기 떄문에 이 점화식을 이용하면 되겠다고 생각함
    선택 근거: 모든 연산이 한 방향(값이 증가)이기 때문에 DP로도 간단히 해결 가능하다고 판단함
    핵심 로직: Bottom-up 방식으로 시작 숫자부터 3가지 연산한 숫자의 연산 횟수를 구하며 목표 숫자의 연산 횟수를 구함
*/

#define INF 1000001

int dp(int x, int y, int n) {
    if (x == y) return 0;

    vector<int> cnt(y + 1, INF);
    cnt[x] = 0;
    
    for (int i = x; i < y; i++) {
        if (cnt[i] == INF) continue;
        int vals[] = {i + n, i * 2, i * 3};
        for (auto next : vals) {
            if (next > y) continue;
            cnt[next] = min(cnt[next], cnt[i] + 1);
        }   
    }
    
    return cnt[y] != INF ? cnt[y] : -1;
}

int solution(int x, int y, int n) {
    // return bfs(x, y, n);
    return dp(x, y, n);
}