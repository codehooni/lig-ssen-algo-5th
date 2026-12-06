/*

0. 선택근거: 문제에 주어진 과정을 그대로 따라가는 구현 문제

1. 아이디어:
- 빈 문자열이면 빈 문자열 반환
- 카운터('(' +1, ')' -1)가 처음 0이 되는 지점에서 u, v로 분리
- u는 더 이상 나눌 수 없는 균형잡힌 문자열이므로
  u[0] == '('이면 올바른 괄호 문자열
- 올바르면: u + solution(v)
- 아니면: "(" + solution(v) + ")" + (u의 양 끝을 뺀 뒤 괄호 방향을 뒤집은 문자열)

2. 시간복잡도:
- 재귀 단계마다 substr과 문자열 연결로 O(N), 깊이 최대 N/2
- O(N^2): N ⩽ 1,000

3. 자료구조:
- u, v: string

*/

#include <tuple>
#include <utility>
#include <string>

using namespace std;

pair<string, string> split(string& w) {

    int bal = 0;
    for (int i = 0; i < w.size(); i++) {
        bal += (w[i] == '(') ? 1 : -1;
        if (bal == 0) return {w.substr(0, i + 1), w.substr(i + 1)};
    }

    return {"", ""};
}

bool isRight(string& u) {
    return u[0] == '(';
}

string trimAndFlip(string& u) {
    string res = "";
    for(int i = 1; i < u.size() - 1; i++) res += (u[i] == '(') ? ')' : '(';
    return res;
}
    
string solution(string p) {
    if(p.empty()) return "";
    
    string u, v;
    tie(u, v) = split(p);
    
    if(isRight(u)) return u + solution(v);

    return "(" + solution(v) + ")" + trimAndFlip(u);
}