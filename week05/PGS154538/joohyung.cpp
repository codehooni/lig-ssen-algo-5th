#include <string>
#include <vector>
#include <queue>
using namespace std;

// 알고리즘: BFS
// 시간 복잡도: O(y)
// 풀이방법:
// 1) x에서 시작해 *2, *3, +n 세 가지 연산으로 만들 수 있는 수를 BFS로 탐색
// 2) 연산은 수를 키우기만 하므로 y보다 큰 값은 버림
// 3) BFS에서 처음 방문한 시점의 연산 횟수가 최솟값이므로, y에 닿으면 바로 반환

int solution(int x, int y, int n) {
    
    vector<int> visited(y+1,-1); // visited 배열 현재 -1로 초기화 (방문되지 않았다)
    queue<int> q;
    
    // Step1: 시작 값 설정
    q.push(x);
    visited[x]=0;
    
    // Step2: BFS 로직
    while(!q.empty()) {
        int cur = q.front();
        q.pop();
        for (int i = 0; i < 3; i ++)
        {
            int tmp;
            if(i == 0) // Case 1: 현재 값에서 2를 곱하라
            {tmp=cur*2; }
            else if (i==1) { // Case 2: 현재 값에서 3을 곱하라
                tmp = cur*3;
            }
            else { // Case 3: 현재 값에서 n을 더하라
                tmp=cur+n;
            }
            
            if (tmp<=y && visited[tmp] == -1) { // queue의 push가 가능한 경우
                visited[tmp]=visited[cur]+1;
                q.push(tmp);
            }
        }
    }
    return visited[y];
}