#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/*
    1. 핵심 로직: 문자 후보군에서 하나씩 선택한 이후, 출력 직전에 모음/자음 충족 여부를 확인한다.
                 암호의 순서는 정해져 있으므로, 어떤 문자를 암호로 사용할지만 정하면 되므로, 백트래킹을 통해서
                 쉽게 구할 수 있다.
                 다만 C와 L의 크기가 작으므로, 조합 완전탐색을 통해서 해결하였다.
                 
    2. 선택 근거: 시간복잡도: O(C log C + binom{C}{L} * L)안에 해결 가능하다.
                 # binom{C}{L}의 최악의 경우 = binom{15/2}{15} = 6,435
*/

int getAlpha(char c)  { return (c - 'a'); }
char makeAlpha(int c) { return (c + 'a'); }

int L, C;
vector<int> CodeList;
vector<int> vowel = {0, 4, 8, 14, 20};  // 'a', 'e', 'i', 'o', 'u'

string codes;
vector<int> code;

// 모음여부: vowel에서 c 검색
bool isVowel(int c) {
    if (find(vowel.begin(), vowel.end(), c) != vowel.end()) return true;
    return false;
}


void makeCode(int idx) {
    if (static_cast<int>(code.size()) == L) {
        int v = 0;
        for (int c : code) { if (isVowel(c)) v++; }
        if (v < 1 || L - v < 2) return;
        codes = "";
        for (int i = 0; i < L; i++) codes += makeAlpha(code[i]);
        cout << codes << '\n';
        return;
    }

    for (int i = idx; i < C; i++) {
        code.push_back(CodeList[i]);
        makeCode(i+1);
        code.pop_back();
    }
}

int main()
{
    cin >> L >> C;
    CodeList.reserve(C);
    char temp;
    for (int i = 0; i < C; i++) {
        cin >> temp;
        CodeList.push_back(getAlpha(temp));
    }
    sort(CodeList.begin(), CodeList.end());

    makeCode(0);
    
    return 0;
}
