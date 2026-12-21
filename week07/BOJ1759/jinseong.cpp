#include <iostream>
#include <algorithm>
#include <vector>
#include <sstream>
#include <cstdio>

using namespace std;

/*
    시간 복잡도: O(c_C_l) (c = 문자열 길이, l은 암호 길이)
    접근 방식 및 선택 근거:
        1. 경우의 수가 커지는 구간(대략 15_C_7)도 범위가 크지 않아 완전탐색으로 모든 암호를 구해 검사하고 출력하면 되겠다고 생각함
        2. 암호 조건 검사 시 탐색 횟수를 줄이기 위해 방문 배열을 활용
    핵심 로직:
        1. 오름차순인 암호를 출력하기 위해 문자열을 오름차 정렬
        2. 암호 길이를 만족하는 모든 문자열을 구함
        3. 2번에서 구한 문자열이 암호 조건에 부합하면 출력
*/

#define ALPHA_LEN 'z' + 1

int L, C;
vector<char> texts;

bool isValid(bool *alpha) {
    int vowelCnt = 0;

    for (char v : "aeiou") {
        vowelCnt += alpha[v]; 
    }

    return vowelCnt >= 1 && (L - vowelCnt) >= 2;
}

void combi(int start, int n, int k) {
    static string pwd;
    static bool alpha[ALPHA_LEN];

    if (k == 0) {
        if (isValid(alpha)) cout << pwd << endl;
        return;
    }

    for (int i = start; i < n; i++) {
        char text = texts[i];
        pwd += text;
        alpha[text] = true;
        combi(i + 1, n, k - 1);
        alpha[text] = false;
        pwd.pop_back();
    }
}

void input_data() {
    string tmp;
    char ch;

    cin >> L >> C;
    getchar(); // 버퍼 플러시
    getline(cin, tmp);
    stringstream ss(tmp);
    while (ss >> ch) texts.push_back(ch);
    sort(texts.begin(), texts.end()); // 오름차로 암호를 출력하기 위함
}

int main(void) {
    input_data();
    combi(0, C, L);
    return 0;
}