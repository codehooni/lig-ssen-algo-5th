#include <iostream>
#include <string>

using namespace std;

string str, bomb;

/*
1 <= str.length() <= 1,000,000
1 <= bomb.length() <= 36

str  : 입력받은 문자열
bomb : 폭발 문자열

핵심 로직: 스택을 이용한 문자열 폭발 처리


*/

void input_data() {
    cin >> str >> bomb;
}

void process() {
    string st;
    int len = bomb.length();

    for (char c : str) {
        st.push_back(c);

        if (st.size() < len) continue;

        if (st.back() != bomb.back()) continue;

        bool flag = true;

        for (int i = 0; i < len; i++) {
            if (st[st.size() - len + i] != bomb[i]) {
                flag = false;
                break;
            }
        }

        if (flag) {
            st.resize(st.size() - len);
        }
    }

    if (st.empty()) {
        cout << "FRULA\n";
    }
    else {
        cout << st << '\n';
    }
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    input_data();
    process();

    return 0;
}