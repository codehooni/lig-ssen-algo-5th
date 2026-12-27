#include <string>
#include <vector>
#include <climits>
/* // 초기 중복 순열 풀이 시간 overflow 발생
using namespace std;
vector<int> answer;
vector<int> shots;
int delta = -1;
void DFS(const int&n, const vector<int> &info, vector<int>& shots,int &count){
    if (count==n){
        int tmp=0;
        for(int i=0;i<10;i++){
            if (shots[i]==0 && info[i]==0) continue;
            if(shots[i]>info[i]) tmp+=(10-i);
            else tmp-=(10-i);
        }
        if (tmp>0) {
            if (tmp>delta) {
                delta=tmp;
                answer=shots;
            }
            else if(tmp==delta){
                for (int i=10;i>=0;i--){
                    if (shots[i]!=answer[i]){
                        if (shots[i] > answer[i]) answer=shots;
                        break;
                    }
                }
            }
        }
        return;
    }
    for (int i=0;i<=10;i++){
        if (shots[i] > info[i]) continue;
        shots[i]+=1;
        count++;
        DFS(n,info,shots,count);
        count--;
        shots[i]-=1;
    }
    
    
}
vector<int> solution(int n, vector<int> info) {
    shots.resize(11,0);
    int count=0;
    DFS(n,info,shots,count);
    if (answer.empty()) answer.push_back(-1);
    return answer;
}
*/


/*
알고리즘: DFS, 백트렉킹
직관: 중복 순열로 문제를 풀면 실행 시간 초과가 나타나는 경우가 있으므로 해당 점수를 취할지 안 취할지 여부인 조합을 활용함

*/
#include <string>
#include <vector>

using namespace std;
vector<int> shots; // 현재 궁수가 쏠 화살들을 저장하는 함수
vector<int> answer;
int delta=-1; // 점수 차이를 저장하는 변수
void DFS(const int& n, const vector<int> & info, vector<int> & shots,int count,int cur){
    if (count == n || cur > 10){ // 종료 조건
        
        if (count <= n) shots[10] = n-count; // 남은 화살들을 0점에 다 채운다
        
        int tmp=0;
        for (int i=0;i<=10;i++){ // 점수차 계산
            if(info[i]==0 && shots[i]==0) continue;
            if (shots[i]>info[i]) tmp+=(10-i);
            else tmp-=(10-i);
        }

        if (tmp >0){
            if (tmp>delta){ //점수차를 갱신하는 경우
                delta = tmp;
                answer=shots;
            }
            else if (tmp==delta){ // 동일한 점수차인 경우 answer 갱신
                for(int i=10;i>=0;i--){
                    if (shots[i]!=answer[i]){
                        if (shots[i]>answer[i]) answer=shots;
                        break;
                    }
                }
            }
        }
        return;
    }
    for(int i=0;i<2;i++){
        if(i==0)// Case 1: 현재 점수를 취하는 경우
        {
            if (n-count>info[cur]){
                shots[cur]=info[cur]+1;
                count+=info[cur]+1;
                DFS(n,info,shots,count,cur+1);
                count-=info[cur]+1;
                shots[cur]=0;
            }    
        }
        else{ // Case 2: 현재 점수를 취하지 않는 경우
            DFS(n,info,shots,count,cur+1);
        }
    }
}
vector<int> solution(int n, vector<int> info) {
    shots.resize(11,0);
    DFS(n,info,shots,0,0);
    if (answer.empty()) answer.push_back(-1);
    return answer;
}