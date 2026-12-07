#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <queue>
using namespace std;
//bfs로 풀었습니다
int D(int n){
    return 2*n % 10000;
}
int S(int n){
    if(n==0) return 9999;
    return n-1;
}
int L(int n) {
    return (n % 1000) * 10 + n / 1000;
}

int R(int n) {
    return (n % 10) * 1000 + n / 10;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T; cin >> T;
    vector<string> answer;
    for(int i=0;i<T;i++){
        int a,b; cin >> a >> b;
        bool visited[10000] = {false};

        queue<pair<int,string>> q;
        visited[a] = true;
        q.push({a,""});

        while(!q.empty()){
            int f = q.front().first; string f_s=q.front().second; q.pop();
            if(f==b){
                //cout << f_s << endl;
                answer.push_back(f_s);
                break;
            }
            
            if(!visited[D(f)]){
                visited[D(f)] = true;
                q.push({D(f),f_s+'D'});
            }
            if(!visited[L(f)]){
                visited[L(f)] = true;
                q.push({L(f),f_s+'L'});
            }
            if(!visited[R(f)]){
                visited[R(f)] = true;
                q.push({R(f),f_s+'R'});
            }
            if(!visited[S(f)]){
                visited[S(f)] = true;
                q.push({S(f),f_s+'S'});
            }
        }

    }
    for(int i=0;i<T;i++){
        cout << answer[i] << endl;
    }


}