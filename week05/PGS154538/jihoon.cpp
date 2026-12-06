/*

0. 선택근거
- 처음에 부루트포스를 생각했다가 최단 경로가 안 되어서 BFS가 생각났다.
AI 사용:
- BFS로 다 푸니 시간 초과가 났다.
- 해결하기 위해 우선순위 큐를 써봤다. num과 cnt를 기준으로 모두 해봐도 안 되었다.
- AI에게 visited를 사용하라는 조언을 받아서 사용하여 해결했다.

1. 아이디어
- BFS로 풀고 싶다. 최소 횟수 이기 때문에
- BFS로 돌리는데 만약 숫자가 커지면 가지치기

2. 시간복잡도
- 정점: x ~ y 사이의 숫자 → V ≤ y
- 간선: 숫자마다 3개 → E ≤ 3y
- O(V + E) = O(y), y ≤ 1,000,000

3. 자료구조
- q: queue<pair<int, int>>

*/


#include <string>
#include <vector>
#include <queue>
#include <algorithm> // pair

using namespace std;

int solution(int x, int y, int n) {    
    
    vector<bool> visited(y + 1, false);
    queue<pair<int, int>> q;
    
    q.push({x, 0});
    visited[x] = true;
    
    while(!q.empty()) {
        auto [num, cnt] = q.front(); q.pop();
        cnt = abs(cnt);
        
        if(num == y) return cnt;
        
        for(int next : {num + n, num * 2, num * 3}) {
            if(next > y || visited[next]) continue;
            q.push({next, cnt + 1});
            visited[next] = true;
        }
    }
    
    return -1;
}