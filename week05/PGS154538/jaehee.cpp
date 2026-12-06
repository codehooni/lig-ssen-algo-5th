#include <stdlib.h>
#include <functional>
#include <queue>
/*
    핵심로직:각 조건(더하기n, *2, *3)을 함수로 만든 후, BFS의 상/하/좌/우처럼 해당 함수를 이용하여 최단거리 찾음.
            배열로 방문횟수/카운트 체크

    사용근거 : DSLR을 풀고나니까 비슷하게 풀면되겠다라는 생각을 하였습니다.
                최대 1000000까지라 그냥 배열로 체크해도 되겠다고 생각하였습니다.

    시간복잡도 : O(n^2)

    AI사용 : 처음으로 하나도 안쓰고 푼 문제입니다!
*/

using namespace std;

int plus_n(int x, int n){
    return x+n;
}

int times_2(int x, int n){
    return x*2;
}

int times_3(int x, int n){
    return x*3;
}

int solution(int x, int y, int n) {
    queue<int>q;
    bool visited[1000001]={};
    q.push(x);
    visited[x] = 1;
    vector<function<int(int, int)>>func = {plus_n,times_2,times_3};
    int cnt[1000001]={};
    
    while(!q.empty()){
        int now = q.front();
        q.pop();
        if(now == y){
            return cnt[now];
        }
        for(int i=0; i<3; ++i){
            int next=func[i](now,n);
            if(next>y) continue;
            if(visited[next]==true) continue;
            visited[next] = true;
            cnt[next] = cnt[now]+1;
            q.push(next);
        }
    }
    
    return -1;
}