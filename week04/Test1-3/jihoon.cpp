/*

0. 선택근거
- 단순 구현 문제이다.
- 처음에 getStr에서 while(code[i] != ']') 이 부분을 놓쳤는데 AI에게 틀린 테케를 알려달라고 해서 풀었다.

1. 아이디어
- 문자열을 한 번 반복한다.
- 해당 문자에 따라 반응을 달리한다.
    - isalpha(): answer에 추가한다.
    - isdigit(): getStr(code, i + 2)를 실행한다.
        - while(code[i] != ']') <- AI 사용부분
            - isalpha(): 문자를 while을 돌려 추가한다.
            - isdigit(): getStr(code, i + 2)를 실행한다. 반환값만큼을 문자열에 code[i]번 만큼 더한다. i를 추가한 만큼 증가시킨다. i++;
            - return res;

2. 시간복잡도
- O(N): N ⩽ 30,000

3. 자료구조
- answer: string
- n: int

*/

#include <string>
#include <cctype>

using namespace std;

int getNum(const string& code, int& i) {
    int num = 0;
    while(isdigit(code[i])) num = num * 10 + (code[i++] - '0');
    i++;
    return num;
}

string getStr(const string& code, int& i) {
    string res = "";
    int n = code.size();

    while(i < n) {
        if(code[i] == ']') break;
        if(isalpha(code[i])) res += code[i++];
        else {
            int cnt = getNum(code, i);
            string newRes = getStr(code, i);

            for(int j = 0; j < cnt; j++) res += newRes;
            i++;
        }
    }

    return res;
}

string solution(string code) {
    int i = 0;
    return getStr(code, i);
}
