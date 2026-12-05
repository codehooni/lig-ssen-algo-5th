#include <string>
#include <vector>
#include <stack>

// 알고리즘 : 재귀 호출
// 시간복잡도: O(N^2)
// 풀이 방법: 단순히 해당 문제 설명의 절차대로 진행하였습니다

using namespace std;
string& flip (string &p){
    for(int i=0;i<p.length();i++) {
        if (p[i]=='(') p[i]=')';
        else if (p[i]==')') p[i]='(';
    }
    return p;
}
string repeat(const string &p){
    string answer;
    if (p.empty()) // Step 1:
        return answer;
    string u,v;

    int i=0;
    int count=0;
    bool right=true; // string u가 올바른 괄호 문자열인지 확인하는 변수

    for(i=0;i<p.length();i++){ // Step 2:
        if (p[i]=='(')
        {
            count++;

        }
            
        
        else if (p[i]==')')
            count--;

        // 중간에 ')'가 '('보다 많아진 적이 있으면 올바르지 않은 문자열
        if (count<0) right=false;

        // 처음으로 균형이 맞는 지점 → u는 더 이상 분리할 수 없는 균형잡힌 문자열
        if (count==0) break;
    }
    u=p.substr(0,i+1);
    v=p.substr(i+1); // i+1 == p.length()면 빈 문자열 (예외 없음)

    if (right) // Step 3:
    {
        answer+=u;
        answer+=repeat(v);
        return answer;
    }
        

    else{ // Step 4: 
        answer +="("; // Step 4-1
        // Step 4-2
        answer+=repeat(v);
      
        answer+=")"; // Step 4-3

        // Step 4-4
        u=u.substr(1,u.length()-2);
        answer+=flip(u);

        return answer; // Step 4-5

    }
}
string solution(string p) {
    
    
    return repeat(p);
}
