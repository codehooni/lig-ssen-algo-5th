/*

0. 선택근거: 단순 한 구현 문제

1. 아이디어:
- 빈 문자열은 미리 처리
- w를 u, v로 분리
- if (u == "올바른 괄호 문자열")
    - u에 res를 이어 붙인다.
- else
    - 첫 번째 문자로 '(' 붙이기
    - v에 대해 결과 문자열

2. 시간복잡도:
- O(N^2): N ⩽ 1,000

3. 자료구조:
- answer: string

*/

#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

pair<string, string> split(string& w) {
    if(w.empty()) return {"", ""};
    
    stack<char> s;
    int idx = 0;
    s.push(w[idx++]);
    
    while(!s.empty()) {
        char c = s.top();
        if(c == w[idx]) s.push(w[idx++]);
        else {
            s.pop();
            idx++;
        }
    }
    
    return {w.substr(0, idx), w.substr(idx, w.size() - idx)};
}

bool isRight(string& w) {
    stack<char> s;
    
    for(auto& c: w) {
        if(c == '(') s.push('(');
        else {
            if(s.empty()) return false;
            else s.pop();
        }
    }
    
    return s.empty();
}
    
string solution(string p) {
    if(p.empty()) return "";
    
    string u, v;
    tie(u, v) = split(p);
    
    if(isRight(u)) return u + solution(v);

    string answer = "(";
    answer += solution(v);
    answer += ')';
    for(int i = 1 ; i < u.size() - 1; i++) answer.push_back(u[i] == '(' ? ')' : '(');

    return answer;
}