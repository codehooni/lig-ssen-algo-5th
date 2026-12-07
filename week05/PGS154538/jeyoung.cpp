#include <string>
#include <vector>
#include <queue>
using namespace std;

bool visited[1000001] = {false};
int solution(int x, int y, int n) {
    //bfs이용하여 풀었습니다
    
    queue<pair<int,int>> q;
    visited[x] = true;
    q.push({x,0});
    while(!q.empty()){
        pair<int,int> front = q.front(); q.pop();
        if(front.first == y){
            return front.second;
        }
        
        if(front.first + n<=y&&!visited[front.first + n]){
            visited[front.first+n]=true;
            q.push({front.first+n,front.second+1});
        }
        if(front.first * 2<=y&&!visited[front.first * 2]){
            visited[front.first*2]=true;
            q.push({front.first*2,front.second+1});
        }
        if(front.first * 3<=y&&!visited[front.first * 3]){
            visited[front.first*3]=true;
            q.push({front.first*3,front.second+1});
        }   
    }
    return -1;
}