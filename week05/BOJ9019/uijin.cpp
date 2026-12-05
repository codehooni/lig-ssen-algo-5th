#include <iostream>
#include <string>
#include <queue>
using namespace std;

// 접근 방식 : 초기값에서 최종값으로 바꾸는 최소 길이 명령어 하나만 반환하면 되니 BFS 탐색을 사용.
//    입력된 명령어와 변환된 값을 구조체로 묶고 큐를 사용해 탐색.
// 자료 구조 선정 이유 :
// 1. 구조체 : 변환된 정수와 해당 정수까지의 명령어 문자열을 함께 관리하기 위해 사용.
// 2. 큐 : 최소 길이 명령어를 반환해야 되니 FIFO 방식으로 탐색하는 큐를 사용.
// 3. 배열 : 변환 가능한 int 범위가 0~9999 한정이므로 각 정수를 인덱스로 사용하며 방문 기록을 관리하기 위해 사용.
// 시간 복잡도 : O(N*L). N : 탐색 가능한 상태의 수(10000 이하), L : 생성되는 명령어 문자열의 최대 길이.

struct text_pair{
    int index;
    string calculate_order;
};
// 명령어에 따른 변환 함수.
int calculate_D(int a){
    return (2*a)%10000;
}
int calculate_S(int a){
    return ((a==0)? 9999:a-1);
}
int calculate_L(int a){
    return ((a*10001)/1000) % 10000;
}
int calculate_R(int a){
    return ((a*10001)/10) % 10000;
}

string calculate_BFS(int start,int end){
    text_pair visited[10000];
    queue<text_pair> q;
    
    q.push({start,""});
    
    while (visited[end].calculate_order==""){
        text_pair cur=q.front();
        
        text_pair A={calculate_D(cur.index) , cur.calculate_order+"D"};
        text_pair B={calculate_S(cur.index) , cur.calculate_order+"S"};
        text_pair C={calculate_L(cur.index) , cur.calculate_order+"L"};
        text_pair D={calculate_R(cur.index) , cur.calculate_order+"R"};
        
        if (visited[A.index].calculate_order.empty() && A.index!=start){
            visited[A.index]=A;
            q.push(A);
        }
        if (visited[B.index].calculate_order.empty() && B.index!=start){
            visited[B.index]=B;
            q.push(B);
        }
        if (visited[C.index].calculate_order.empty() && C.index!=start){
            visited[C.index]=C;
            q.push(C);
        }
        if (visited[D.index].calculate_order.empty() && D.index!=start){
            visited[D.index]=D;
            q.push(D);
        }
        
        q.pop();
    }
    
    return visited[end].calculate_order;
}

int main(){
    int N,no1,no2;
    cin >> N;
    for (int i=0;i<N;i++) {
        cin >> no1 >> no2;
        cout << calculate_BFS(no1,no2) << "\n";
    }
    return 0;
}