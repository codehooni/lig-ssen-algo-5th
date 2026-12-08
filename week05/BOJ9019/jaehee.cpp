#include<iostream>
#include<vector>
#include<queue>
#include<string>
#include<functional>
#include<set>
using namespace std;

/*
핵심로직:D,S,L,R에 해당하는 함수를 만들어 BFS를 돌리되, 이전의 격자의 상하좌우 대신 DSLR로 돌림.
        L,R에선 4자리가 안되는경우 앞에 0을 추가함.
        그렇게 BFS로 찾은 최단거리의 경로 문자열을 반환함.

사용근거: 시작지점과 끝지점이 주어지는걸 보고 BFS라는걸 바로 보았음. 그리고 DSLR이 상/하/좌/우와 느낌이
            똑같아서 이걸로 BFS를 돌라는 거구나라는걸 바로 알았습니다.
            
시간복잡도 : 
AI사용여부: 문제 이해를 잘 못해서 L,R일때 0처리하는게 문제였습니다.
            L,R에서 deque로 일일히 넣고/빼고 했는데 시간초과가 계속 나서 AI도움으로 풀었습니다.(시간초과 이유 물어보다가
            문제 이해를 잘못했다는걸 깨달았습니다.)
            그리고 맨처음 visited를 set으로 설정해서 중복 체크 하도록 짰었는데, 시간초과가 계속 나서 AI에게 물어보니까
            최대 10000까지라서 그냥 배열을 사용해도 된다고 하더라구요.. 그래서 그렇게 수정하였습니다.
            그리고  벡터에 <function<int(파라미터)>>로 함수도 집어넣을 수 있다는걸 알았습니다. 
            set이 시간복잡도 자체는 작아도, 메모리에 흩어져있는걸 일일히 찾으러 다녀
            배열을 도는것 보다 느리다는 사실을 배웠습니다.
            또한 deque도 계속해서 돌다보니 메모리를 계속 할당하게되어 시간을 엄청 
            많이 잡아먹는다는 걸 알았습니다.. 


           
*/

int D(int n){
    n*=2;
    if(n>=10000){
        n=n%10000;
    }
    return n;
}

int S(int n){
    n-=1;
    
    if(n<0){
        return n=9999;
    }
    return n;
}
int L(int n){
    int num=0;
    num = (n/1000)+((n%1000)*10);
    return num;
}

int R(int n){
    
    int num;
    num = ((n/10)+((n%10)*1000));
    return num;
}

string BFS(int n, int ans){\
    queue<int>calc;
    vector<function<int(int)>>func = {D,S,L,R};
    vector<char>name = {'D','S','L','R'};
    queue<string>answer;
    //set<int>visited;
    bool visited[10000] ={};
    string solution;
    int x=0;
    calc.push(n);
    visited[n]=1;
    //visited.insert(n);
    answer.push(solution);
    while(!calc.empty()){
        x=calc.front();    //현재지점 입력
        calc.pop();
        solution = answer.front();
        answer.pop();
        if(x == ans){    
            return solution;          
        }
        for(int i=0; i<4; ++i){
            int next = func[i](x);
            
            if(visited[next]) continue;
            
            visited[next]= true;
            calc.push(next);
            answer.push(solution+name[i]);
        }
    }
    return solution;
}


int main(){
    int T;
    int x;
    int y;
    cin>>T;
    vector<int>quest;
    vector<int>answer;
    vector<string>solution;
    for(int i=0; i<T; ++i){
        cin >> x >> y ;
       cout<<BFS(x, y) << "\n";
    }
    return 0;

}

/*
 아래는 deque로 짰던 코드입니다. 반복해서 할당하니 오래걸릴수 밖에 없더라구요.
            그냥 deque 사용한걸 기록해놓고 싶어서 같이 올립니다.
            
deque<int>s;
    int len=0;
    do{
        len++;
        s.push_front(n%10);
        n/=10;
    }while(n>0);
    if(len<4){
        for(int i=0; i<4-len; ++i){
            s.push_front(0);
        }   
    }
    int x = s.front();
    s.push_back(x);
    s.pop_front();
    
    for(int i:s){
        num=num*10+i;
    }
*/