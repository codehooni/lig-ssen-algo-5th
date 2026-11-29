/*

0. 선택근거
- 단순 구현 문제이다.
- 처음에 getStr에서 while(code[i] != ']') 이 부분을 놓쳤는데 AI에게 틀린 테케를 알려달라고 해서 풀었다.


1. 아이디어
- 문자열을 한 번 반복한다. 위치 i는 int& 로 모든 재귀가 공유한다.
- getStr(code, i): ']'를 만나거나 문자열이 끝날 때까지 반복한다. <- AI 사용부분
    - isalpha(): res에 추가하고 i++ 한다.
    - isdigit():
        - getNum(code, i)로 반복 횟수 cnt를 읽는다. (숫자를 읽고 '['까지 건너뜀)
        - getStr(code, i)를 재귀 호출해 괄호 안 문자열 newRes를 구한다.
        - newRes를 cnt번 res에 더한다.
        - i++ 로 ']'를 건너뛴다.
    - return res;
- solution(): i = 0 으로 getStr(code, i)를 호출한다.

2. 시간복잡도
- O(N): N ⩽ 30,000

3. 자료구조
- answer: string
- n: int

4. 수정 사항 (리팩터링)
- 전역 변수 i 제거 -> int& i 로 넘겨서 위치를 공유한다.
- string code 값 복사 -> const string& code 로 넘겨서 매 호출마다 복사하지 않는다.
- 숫자 파싱을 getNum()으로 분리했다. 숫자를 읽고 '['까지 건너뛴다.
- getStr()은 ']'를 만나면 break 하고, 호출한 쪽에서 i++로 ']'를 건너뛴다.
- 문자열 끝(i < n) 체크를 추가했다.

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

    while(i < n && code[i] == ']') {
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
