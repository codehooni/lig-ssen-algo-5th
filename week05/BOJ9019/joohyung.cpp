#include <iostream>
#include <queue>
#include <string>
#include <vector>

#define MAX_N (10000)
using namespace std;

// 알고리즘: BFS
// 시간복잡도: 테스트 케이스당 O(N) (N = 10,000, 상태당 연산 4개)
// 풀이 방법:
//   - 0~9999의 각 수를 상태(정점)로, D/S/L/R 연산을 간선으로 보고 A에서 BFS를 수행한다.
//   - BFS는 연산 횟수가 적은 순서로 상태를 방문하므로, B에 처음 도달했을 때의 경로가 최소 연산 경로이다.
//   - visited[x]: 상태 x를 이미 큐에 넣었는지 여부 (중복 방문 방지)
//   - hist[x]   : A에서 x까지 오는 데 사용한 연산 문자열

int Double (const int &a){
    return (a*2)%MAX_N;
}
int Sub (const int &a){
   return a == 0 ? 9999 : a - 1; 
}
int turnL(const int &a) {
    int digit[4];
    int tmp=a;
    for (int i=3;i>=0;i--){
        digit[i]=tmp%10;
        tmp/=10;
    }

    int answer = 0;
    for(int i=1;i<=3;i++) {
        answer=answer*10+digit[i];
    }
    answer=answer*10+digit[0];
    return answer;
}

int turnR(const int &a) {
    int digit[4];
    int tmp=a;
    for (int i=3;i>=0;i--){
        digit[i]=tmp%10;
        tmp/=10;
    }

    int answer =digit[3];
    for(int i=0;i<3;i++) {
        answer=answer*10+digit[i];
    }
    return answer;
}

int main(){
    int T;
    cin >> T;

    for (int i=0;i<T;i++) {
        int A, B;
        cin >> A >> B;

        vector<bool> visited(MAX_N, false);

        vector<string> hist (MAX_N,"");
        queue<int> q;
        q.push(A);
        visited[A]=true;
        while(!q.empty()) {
            int cur=q.front();
            q.pop();

            if (cur==B) {
                cout<<hist[cur]<<endl;
                break;
            }

            int nextD=Double(cur);
            if(!visited[nextD]) {
                hist[nextD]=hist[cur]+"D";
                visited[nextD]=true;
                q.push(nextD);
            }

            int nextS=Sub(cur);
            if(!visited[nextS]) {
                hist[nextS]=hist[cur]+"S";
                visited[nextS]=true;
                q.push(nextS);
            }

            int nextL=turnL(cur);
            if(!visited[nextL]) {
                hist[nextL]=hist[cur]+"L";
                visited[nextL]=true;
                q.push(nextL);
            }

            int nextR=turnR(cur);
            if(!visited[nextR]) {
                hist[nextR]=hist[cur]+"R";
                visited[nextR]=true;
                q.push(nextR);
            }
        }
    }
    return 0;
}