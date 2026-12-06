// PGS 154538 숫자 변환하기
// 답지 보고 학습중입니다.

#include <string>
#include <vector>
#include <queue>
 
using namespace std;
 
int visited[1000001];
 
int _y, _n;
 
int bfs(int x)
{
    queue<int> q;
    visited[x] = 1;
    q.push(x);
    
    while(!q.empty())
    {
        int a = q.front();
        q.pop();
        
        if(a == _y)
        {
            return visited[a] - 1;
        }
        
        int nx = a + _n;
        if(!visited[nx] && nx <= 1000000)
        {
            visited[nx] = visited[a] + 1;
            q.push(nx);
        }
        
        nx = a * 2;
        if(!visited[nx] && nx <= 1000000)
        {
            visited[nx] = visited[a] + 1;
            q.push(nx);
        }
        
        nx = a * 3;
        if(!visited[nx] && nx <= 1000000)
        {
            visited[nx] = visited[a] + 1;
            q.push(nx);
        }
    }
    
    return -1;
}
 
 
int solution(int x, int y, int n) {
    _n = n;
    _y = y;
    
    return bfs(x);
}
