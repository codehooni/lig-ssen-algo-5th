#include <string>
#include <vector>

using namespace std;

/*
핵심 로직: 앞에서부터 순차적으로 [반복횟수], [반복 문자열]을 pair<string,int>로 받아서 삽입
로직 근거: 앞에서부터 확인하면 안쪽 앞축이 먼저 풀리게 된다.
시간복잡도: [code 길이] * [압축 깊이]
*/

string solution (string code) {
    vector<pair<string, int>> st;  // st: 문자열, 압축횟수
    string cur;
    int num = 0;

    for (char ch : code) {
        // 1. 숫자일 경우 압축횟수로 받음
        if (ch >= '0' && ch <= '9') {
            num = num * 10 + (ch - '0');
        // 2. 괄호 시작 시 숫자 종료, 압축문자 시작
        } else if (ch == '[') {
            st.push_back({cur, num});
            cur.clear();
            num = 0;
        // 3. 괄호 종료 시 압축 해제
        } else if (ch == ']') {
            auto [prev, rep] = st.back();  // prev = 압축된 문자열, rep = 압축된 횟수
            st.pop_back();
            string expanded;
            expanded.reserve(cur.size() * rep);
            for (int i = 0; i < rep; i++) expanded += cur;
            cur = prev + expanded;
        // 4. 일반문자 -> cur 삽입
        } else {
            cur += ch;
        }
    }
    return cur;
}
