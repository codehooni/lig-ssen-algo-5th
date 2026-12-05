#include <string>
#include <vector>
#include <algorithm>

using namespace std;

/*
    시간 복잡도: O(N^2) (전역 변수에 누적하면 O(N)이 가능하다고 하나, 최대 범위가 작으므로 가독성을 선택함)
    접근 방식: 주어진 변환 과정을 수행하도록 재귀 함수를 구현하면 되겠다고 생각함
    선택 근거: 괄호 변환 과정에서 v에 대해 첫 단계부터 재실행해야 하기 때문에 재귀 함수가 적합하다고 판단함
    핵심 로직: 
        1. 괄호가 한종류이므로 숫자 카운팅을 통해 괄호가 올바른지 확인
        2. 올바르지 않다면 괄호를 u와 v로 나누고 v에 대해 1단계부터 과정을 재수행
        3. u가 올바른이냐 균형 잡힌이냐에 따라 조건에 맞게 변형해 v와 결합 
*/

// 숫자 카운팅을 통해 괄호가 올바른지 검사
bool isCorrect(int s, int e, string& p) {
    int wrongCnt = 0;
    for (int i = s; i < e; i++) {
        if (p[i] == '(') ++wrongCnt;
        else if (wrongCnt == 0) return false;
        else --wrongCnt;
    }
    return wrongCnt == 0;
}

// 균형잡힌 괄호로 u를 분리
string getU(int s, int e, string& p) {
    string u = "";
    int pairCnt = 0;
    
    for (int i = s; i < e; i++) {
        char cur = p[i];
        if (!u.empty() && pairCnt == 0) break;
        else if (cur == '(') ++pairCnt;
        else --pairCnt;
        u += cur;
    }
    
    return u;
}

// u가 올바른 괄호가 아닌 경우 u 변환
string newU(string &u) {
    string nu = "";
    for (int i = 1; i < u.size() - 1; i++) {
        nu += u[i] == '(' ? ')' : '(';
    }
    return nu;
}

string toCorrectBracket(int s, int e, string& p) {
    if (s >= e) return "";
    
    string u = getU(s, e, p);
    int last = s + u.size();

    if (isCorrect(s, last, p)) {
        return u + toCorrectBracket(last, e, p);
    } else {
        return '(' + toCorrectBracket(last, e, p) + ')' + newU(u);
    }
}

string solution(string p) {
    if (isCorrect(0, p.size(), p)) return p;
    return toCorrectBracket(0, p.size(), p);
}