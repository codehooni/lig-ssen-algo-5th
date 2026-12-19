/*

0. 선택근거
- 당연히 브루트포스를 하면 초과가 나겠지?
- 무조건 O(N)을 만들어야 한다.

- 처음에 deque를 사용하다가 중간에 있는 값을 확인할 방법이 없었다. 

AI 도움
- deque 없이 ans 하나를 스택처럼 쓰면 된다는 힌트를 받았다.
- 마지막 글자만 보고 지우면 안 되고, ans의 끝부분 전체가 boom과 같은지 확인해야 한다.
- string::find는 못 찾으면 false가 아니라 string::npos를 반환한다.

1. 아이디어
- 문자열을 돌다가 중간에 boom의 마지막 문자가 나오면 마지막 문자열이 boom인지 확인하고 삭제

2. 시간복잡도
- O(NB); N ≤ 1,000,000, B ≤ 36

3. 자료구조
- ans: string

*/

#include <iostream>
#include <string>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, boom, ans; cin >> s >> boom;

    for(char c: s) {
        ans.push_back(c);
        if(ans.size() >= boom.size() && c == boom.back()
            && ans.substr(ans.size() - boom.size()) == boom)
                ans.resize(ans.size() - boom.size());
    }

    cout << (ans.empty() ? "FRULA" : ans);

    return 0;
}
