#include <string>
#include <vector>
#include <unordered_set>
using namespace std;

// 접근 방법 : BFS 방식으로 집합의 모든 원소에 대해 3종류 연산을 수행. 연산 결과를 신규 집합에 삽입 후 두 집합을 교환하여 기존 집합 갱신.
// 자료 구조 선택 이유 :  연산의 결과 삽입 시 중복된 값은 제외하고, 포함 여부 검사에서 저장 순서도 관계 없으므로 unordered_set 사용.
// 시간 복잡도 : O(N*L).
// N : 입력 가능한 정수의 개수(y-x+1), L : 최대 탐색 깊이.

// 세 연산은 모두 증가 함수이므로 연산 과정에서 기준치를 초과할 경우는 미삽입.
void calculate_set(unordered_set<int>& s1, int m, int max_y){
    unordered_set<int> s2={};
    for(int c:s1){
     if(c+m<=max_y){s2.insert(c+m);}
     if(2*c<=max_y){s2.insert(2*c);}
     if(3*c<=max_y){s2.insert(3*c);}
    }
    swap(s1,s2);
}

int solution(int x, int y, int n) {
    int answer = 0;
    unordered_set<int> s={x};
    while(!s.empty()){
        if (s.contains(y)) {
            return answer;
        }
        else{
            calculate_set(s,n,y);
            answer+=1;
        }
    }
    return -1;
}