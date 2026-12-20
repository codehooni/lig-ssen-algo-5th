#include <iostream>
#include<vector>
#include<algorithm>

using namespace std;
/*
핵심로직 : 문자열에 폭발 문자열이 존재하는지 확인하고, 존재하면 폭발 문자열을 제거한다.
         이때 스택을 이용하여 문자열을 하나씩 넣고, 폭발 문자열의 마지막 문자와 같으면
         스택에 있는 문자열과 폭발 문자열을 비교하여 같으면 제거한다.
사용근거 : 스택을 이용하여 문자열을 하나씩 넣고, 폭발 문자열의 마지막 문자와 같으면
        
시간복잡도 : O(n)
AI사용여부 : AI보고 코드 제출하였으며, 혼자서 코드 다시 짜보고 있는 중입ㄴ디ㅏ.

*/
int main() {
    
    string s, bomb;
    cin >> s >> bomb;
    int L = bomb.size();

    string st;
    for (char ch : s) {
        st.push_back(ch);
        if (ch == bomb.back() && (int)st.size() >= L &&
            st.compare(st.size() - L, L, bomb) == 0) {
            st.resize(st.size() - L);
        }
    }

    cout << (st.empty() ? "FRULA" : st) << '\n';
    return 0;
}