#include <iostream>

using namespace std;

/*
    시간 복잡도: O(N)
    접근 방식 및 선택 근거:
        1. 문자열 최대 길이가 100만이므로 완전탐색으로 반복하는건 불가능하다고 판단
        2. 스택으로 문자를 하나씩 누적하며 폭발 문자열인지 검사하고 제거하는 방식으로 접근
    핵심 로직:
        1. "문자열 길이 < 폭발 문자열 길이"이면 해당 문자열을 반환
        2. 문자를 하나씩 누적하며 폭발 문자열 길이보다 길어지면 끝에서부터 폭발 문자열과 동일한지 검사
        3. 폭발 문자열이면 문자열의 마지막 인덱스를 폭발 문자열 시작 위치로 이동시켜 2번 반복 수행
*/

#define MAX_N 1000000

int main(void) {
	string str, bombStr;
	char ans[MAX_N];
	int eIdx = 0;

	cin >> str;
	cin >> bombStr;

	if (str.size() < bombStr.size()) {
		cout << str << endl;
		return 0;
	}

	int bSize = bombStr.size();
	for (char c : str) {
		ans[eIdx++] = c;

		int i = 1;
		while (eIdx >= bSize && i <= bSize && ans[eIdx - i] == bombStr[bSize - i]) ++i;
		if (i > bSize) eIdx -= --i;
	}

	ans[eIdx] = '\0';
	cout << (eIdx != 0 ? ans : "FRULA") << endl;
	return 0;
}