#include <string>
using namespace std;

// 접근 방식 : 입력 문자열을 앞에서부터 한 글자씩 검사. 맨 처음 확인된 '균형잡힌 괄호'가 더 이상 나눌 수 없는  u이므로, 그 부분을 경계로 u와 v를 분리한다. 그 후 v를 재귀적으로 변환하여 결과를 결합한다.
// 자료구조 선택 이유 : 문자열의 분리/결합을 수행하기 위해 string 사용.
// 시간 복잡도 : O(N^2). N : 입력 문자열의 길이.

// 입력 문자열의 괄호 방향을 뒤집은 문자열 반환 함수.
string changing(const string& q){
    string answer="";
    for (char c:q){
        answer+= ( c=='(' ? ')' : '(' );
    }
    return answer;
}

// 올바른 괄호 문자열 판별 함수. 앞에서부터 괄호를 세는 동안 닫는 괄호가 여는 괄호보다 많아져서는 안되며, 최종적으로 괄호 개수는 동일해야 한다.
bool correct_string(const string& r){
    int a=0;
    for(char c:r){
        a+= (c=='('? 1:-1);
        if(a<0){return false;}
    }
    return (a==0);
}

string solution(string p) {
    // 1단계
    if (p.empty()) {return "";}
    // 2단계 : 앞에서부터 괄호의 개수를 세면서 여는 괄호와 닫는 괄호가 동일해지는 위치를 기준으로 u와 v로 분리.
    string u,v;
    int n=p.size();
    int a=0;
    for (int i=0; i<n; i++) {
        a+= (p[i]=='('? 1:-1);
        if (a==0) {
            u=p.substr(0,i+1);
            v=p.substr(i+1,n-i-1);
            break;
        }
    }
    // 3단계 또는 4단계
    if (correct_string(u) ) {
        return u+solution(v);
    }
    else{
        string answer="("+solution(v)+")";
        answer+=changing(u.substr(1,u.size()-2));
        return answer;
    }
}