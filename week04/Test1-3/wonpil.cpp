#include <bits/stdc++.h>
using namespace std;

// 핵심로직:
// ']'를 만나면 가장 가까운 '['까지 문자를 추출한다.
// '[' 앞의 반복 횟수를 추출한 뒤 해당 문자열을 반복한다.
// 복원된 문자열을 다시 스택에 넣어서 중첩 괄호를 처리한다.

// 선택근거:
// 중첩된 압축 문자열은 가장 안쪽 괄호부터 복원해야 함.
// 스택의 LIFO 특성을 이용하면 가장 최근에 열린
// 괄호부터 처리할 수 있음.

void process(string& st) {
    string sub = "";
    string mul = "";

    // '['를 만날 때까지 문자 추출
    while (!st.empty() && st.back() != '[') {
        sub += st.back();
        st.pop_back();
    }

    // 뒤에서부터 꺼냈으므로 순서 복원
    reverse(sub.begin(), sub.end());

    // '[' 제거
    st.pop_back();

    // '[' 앞의 반복 횟수 추출
    while (!st.empty() && isdigit(st.back())) {
        mul += st.back();
        st.pop_back();
    }

    reverse(mul.begin(), mul.end());

    int count = stoi(mul);

    // 문자열을 count번 반복하여 스택에 추가
    for (int i = 0; i < count; i++) {
        st += sub;
    }
}

string decode(string& code) {
    string st = "";

    for (char c : code) {

        if (c == ']') {
            process(st);
        }
        else {
            st += c;
        }
    }

    return st;
}

string solution(string code) {
    return decode(code);
}