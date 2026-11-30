#include <string>
#include <vector>
using namespace std;
//1. 핵심 로직: 문자열을 앞에서부터 한 글자씩 보면서 지금 만들고 있는 문자열(cur)과 반복 횟수(num)를 관리한다.
//              숫자면 num = num * 10 + 숫자로 이어 붙여 두 자리 이상도 읽는다.
//              '['를 만나면 지금까지 만든 cur와 num을 스택에 (바깥 문자열, 반복 횟수)로 맡겨 두고, 괄호 안을 새로 만든다.
//              ']'를 만나면 스택에서 꺼낸 바깥 문자열 뒤에 괄호 안(cur)을 k번 이어 붙이고, 그게 새 cur가 된다.
//              영문자는 cur 뒤에 그대로 붙인다.
//2. 선택 근거: 괄호가 여러 겹으로 겹칠 수 있어서, 가장 나중에 연 '['를 가장 먼저 닫는 스택이 맞다.
//              '['마다 바깥 문자열과 반복 횟수를 같이 기억해야 해서, 둘을 pair로 묶어 스택 하나에 넣었다.
//              가장 안쪽 ']'부터 처리되므로 안쪽이 먼저 풀리고, 그 결과가 바깥 괄호 안의 문자열이 된다.
//3. 시간 복잡도: O(N + M) (N은 code 길이, M은 복원된 문자열 길이)

string solution(string code) {
      vector<pair<string, int>> st;   // (바깥 문자열, 반복 횟수)
    string cur;
    int num = 0;
    for (char ch : code) {
        if (ch >= '0' && ch <= '9') {
            num = num * 10 + (ch - '0');      // '1','0' → 10 처럼 두 자리 이상 숫자 처리
        } else if (ch == '[') {
            st.push_back({cur, num});         // 지금까지 만든 것과 반복 횟수를 맡겨 둠
            cur.clear();                      // 괄호 안을 새로 만들기 시작
            num = 0;
        } else if (ch == ']') {
            auto [prev, k] = st.back();       // pair를 꺼내면서 first는 prev, second는 k에 바로 나눠 담음
            st.pop_back();
            prev.reserve(prev.size() + cur.size() * k);   // 붙일 길이만큼 미리 공간을 잡아 다시 할당하는 일을 줄임
            for (int i = 0; i < k; i++) prev += cur;      // 괄호 안을 k번 반복해서 바깥 문자열 뒤에 붙임
            cur = prev;
        } else {
            cur += ch;                        // 영문자는 그대로 붙임
        }
    }
    return cur;
}
