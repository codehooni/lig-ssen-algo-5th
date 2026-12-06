#include <string>
#include <vector>

using namespace std;

/*
각 문자열에 대해 균형/올바른 문자열을 계속 확인하면서 재귀적으로 호출해야함.
*/


// 올바른 문자열: )의 개수가 (의 개수보다 작거나 같다
bool isRight(const string& p) {
    int cnt = 0;    // ')'의 개수
    for (int i = 0; i < p.size(); i++) {
        if (p[i] == ')') {
            // 두 if를 나누어야 cnt 조절가능
            if (++cnt*2 > (i+1)) return false;
        }
    }
    return (p.size() == cnt*2);
}

// 균형 문자열: )의 개수가 (의 개수와 같다 -> 첫 균형문자열 인덱스 찾기
int findBalance(const string& p) {
    int cnt = 0;
    for (int i = 0; i < p.size(); i++) {
        if (p[i] == ')') ++cnt;
        if (cnt * 2 == (i+1)) return i;
    }
    return -1;
}

// p -> u,v 나누기
pair<string, string> getUV(const string& p) {
    int uIdx = findBalance(p)+1;
    string u = p.substr(0, uIdx);
    string v = p.substr(uIdx, p.size() - uIdx);
    return {u, v};
}

// P 반전
string Inv(string p) {
    for (char& c : p)
        c = ( c == ')') ? '(' : ')';
    return p;
}
// p와 p를 나눈 u,v에 대해서 올바른 문자열 변환 과정
string balance(const string& p) {
    if (isRight(p)) return p;
    
    auto [u, v] = getUV(p);
    string balanceV = balance(v); // v에서 재귀수행
    // 올바른 문자열 -> u + balance(v)
    if (isRight(u)) return u + balanceV;
    // 올바른 문자열X -> ( + balance(v) + ) + u.substr(1, u.size()-2)반전
    string resultS = "(" + balanceV + ")";
    string InvU = Inv(u.substr(1, u.size()-2));
    return resultS + InvU;
}

string solution(string p) {
    string answer = "";
    if (p.size() == 0) return p;
    if (isRight(p)) return p;
    
    pair<string, string> uv = getUV(p);
    return balance(p);
}