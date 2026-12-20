#include <iostream>
#include <algorithm>

using namespace std;

int L, C;
char arr[16];
char password[16];

/*
3 <= L <= C <= 15

L : 암호의 길이
C : 주어지는 알파벳의 개수

암호 조건
1. 서로 다른 L개의 알파벳으로 구성
2. 최소 1개의 모음과 2개의 자음을 포함
3. 알파벳이 오름차순으로 배열되어야 함

핵심 로직: 조합 + DFS(백트래킹)

*/

bool is_vowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

void input_data() {
    cin >> L >> C;

    for (int i = 0; i < C; i++) {
        cin >> arr[i];
    }

    sort(arr, arr + C);
}

void process(int depth, int start, int vowel, int consonant) {

    if (depth == L) {
        if (vowel >= 1 && consonant >= 2) {
            password[depth] = '\0';
            cout << password << '\n';
        }
        return;
    }

    for (int i = start; i < C; i++) {

        password[depth] = arr[i];

        if (is_vowel(arr[i])) {
            process(depth + 1, i + 1, vowel + 1, consonant);
        }
        else {
            process(depth + 1, i + 1, vowel, consonant + 1);
        }
    }
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    input_data();

    process(0, 0, 0, 0);

    return 0;
}