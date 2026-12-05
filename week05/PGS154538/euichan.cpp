#include <string>
#include <vector>
#include <cmath>
#include <queue>
#include <cstring>

using namespace std;

/*
 1. 핵심 로직 : BFS에 깊이를 누적해서 풀었다.
 2. 선택 근거
    1) 알고리즘 : 최소 연산 횟수이므로 BFS를 떠올렸고, 그때의 횟수를 구하기 위해 depth를 누적해서 queue에 담았다.
    2) 자료구조 : BFS를 구현하기 위해 queue를 사용했다. 방문 체크는 크기가 1000000정도로 크지 않으므로 정적 배열을 사용했다.
 3. 시간 복잡도 : O(y) -> O(y − x) + memset O(MAX)이고 처음에 방문 배열을 안 써서 O(3^d)로 폭발했었다.
                왜냐하면 경로를 탐색하기 때문에 같은 숫자라도 모두 따로 큐에 들어가기 때문이다.
                또한, 답이 없는 경우에 멈출 수가 없었다.
*/

/*
1. x를 y로 변환
2. x에 n을 더함
3. x에 2를 곱함
4. x에 3을 곱함
5. 최소한의 연산 횟수 구하기
6. n은 y보다 작음

왜 하필 2와 3일까? 어떤 것을 의미할까?
1) 2의 배수 -> 짝수?
2) 3의 배수 -> 음..

연산 우선순위가 있을까?
-> 모르겠네
어떨 때 만들 수 없을까?
-> 너무 커지면?
연산을 거꾸로 할 수 없을까? 그게 더 쉬울까?

크기가 1,000,000이하라서 뭔가 다 해봐도 될 것 같기도 하고..
-> 모든 경우를 다 체크하고, 백트래킹을 해볼까?
어차피 매 시행애서 3번씩 밖에 경우의 수가 없는데

2곱 해봄.
취소
3곱 해봄.
취소
더 해봄.
취소

왜 시간을 초과할까?
-> DFS로 해서 시간을 보장할 수가 없었다.

Bfs 설계
어떤 상태를 저장할 것인가?
visited가 필요한가? 굳이?
그냥 for문 돌면서 queue에 값을 추가하면 되지 않을까?
층에 대한 정보가 필요해서 pair로 queue에 저장했다.
시간 초과가 되었다. 백트래킹이 필요할 듯 일단 81.3점
음.. 엣지 케이스가 안 잡힌다.. 이미 도달한 숫자는 버리는 것이 낫겠다. 말로는 똑같을테니
-> 이거였구나.. 젠장
*/

// void Dfs(int curr, int target, int depth, int n, int &ans)
// {
//     if (ans != -1 && ans <= depth) return;
//     if (curr > target) return;
//     if (curr == target)
//     {
//         if (ans == -1) ans = depth;
//         else ans = min(ans, depth);
//         return;
//     }
    
//     Dfs(curr * 2, target, depth + 1, n, ans);
//     Dfs(curr * 3, target, depth + 1, n, ans);
//     if (curr != n) Dfs(curr + n, target, depth + 1, n, ans);
    
//     return;
// }
int ans = 0;
int visited[1000001];

int Bfs(int x, int y, int n)
{
    queue<pair<int, int>> q;
    q.push({x, 0});
    
    while(!q.empty())
    {
        pair<int, int> curr = q.front();
        q.pop();
        
        if (visited[curr.first]) continue; // 방문 처리하는 것이 핵심
        if (curr.first == y) return curr.second;
        
        if (curr.first * 2 <= y) q.push({curr.first * 2, curr.second + 1});
        if (curr.first * 3 <= y) q.push({curr.first * 3, curr.second + 1});
        if (curr.first + n <= y) q.push({curr.first + n, curr.second + 1});
        
        visited[curr.first] = 1;
    }
    return -1;
}

int solution(int x, int y, int n)
{
    memset(visited, 0, sizeof(visited));
    return Bfs(x, y, n);
}