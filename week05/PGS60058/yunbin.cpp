#include <string>
#include <vector>
#include <string>
#include <iostream>

using namespace std;

/*
균형잡힌 문자열  :   (와 )의 개수가 동일
올바른 괄호문자열:    ()쌍으로 표현가능 => 어떤 위치에서든 )의 개수가 (의 개수보다 작거나 같다

1) w를 균형잡힌 문자열 u, v로 분리
    u: 균형잡힌 문자열로 더 분리 불가능한 형태
2-a) u가 올바른 문자열이면 v에서 1)을 다시 수행
3) 수행한 문자열을 u에 이어붙인 뒤 반환

2-b) u가 올바른 문자열이 아니면 다음을 수행
3) 빈문자열 s = "("
4) v에서 1)을 다시 수행한 문자열을 s에 추가
5) s += ')'
6) u의 첫 문자와 마지막 문자 제거 후 괄호 반전하여 s 뒤에 붙여 반환

u는 앞에서부터 확인할때, 첫 균형 문자열 (=분해 불가)
a: u=올바름   -> u + balance(v)
b: u=균형     -> ( + balance(v) + ) + u.substr(1, u.size()-2)의 반전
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
    return (cnt *2 == p.size()) ? p.size()-1 : -1;
}

// p -> u,v 나누기
pair<string, string> getUV(const string& p) {
    
    int uIdx = findBalance(p)+1;
    //cout << "uIdx=" << uIdx;
    string u = p.substr(0, uIdx);
    string v = p.substr(uIdx, p.size() - uIdx);
    //cout << ", u="<< u << ", v=" << v << endl;
    return {u, v};
}

/*
a: u=올바름   -> u + balance(v)
b: u=균형     -> ( + balance(v) + ) + u.substr(1, u.size()-2)의 반전
*/
string Inv(string p) {
    for (char& c : p)
        c = ( c == ')') ? '(' : ')';
    return p;
}
// p와 p를 나눈 u,v에 대해서 올바른 문자열 변환 과정
string balance(string p, const pair<string,string>& uv) {
    if (isRight(p)) return p;
    
    string balanceV = balance(uv.second, getUV(uv.second)); // v에서 재귀수행
    // 올바른 문자열 -> u + balance(v)
    if (isRight(uv.first)) {
        return uv.first + balanceV;
    }
    // 올바른 문자열X -> ( + balance(v) + ) + u.substr(1, u.size()-2)반전
    string resultS = "(" + balanceV + ")";
    string InvU = Inv(uv.first.substr(1, uv.first.size()-2));
    //cout << endl << resultS << " + " << InvU;
    return resultS + InvU;
}

string solution(string p) {
    string answer = "";
    if (p.size() == 0) return p;
    if (isRight(p)) return p;
    
    pair<string, string> uv = getUV(p);
    return balance(p, uv);
}