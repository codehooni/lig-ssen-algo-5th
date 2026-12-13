#include <iostream>
#include <sstream>

using namespace std;

/*
핵심 로직: 각 톱니바퀴를 string으로 저장하고 문자열의 맨 앞 또는 맨 뒤를 옮기는 방식을 사용하였다.
	- 톱니바퀴간의 연쇄회전: 서로 붙어있는 톱니바퀴의 2번째 자리와 6번째 자리를 비교하여 같으면 회전하는 방식
	- 점수계산방식: 각 톱니바퀴의 맨 앞자리에 비트연산 적용

처음에는 톱니바퀴가 0과 1로 구성되어 비트연산자 사용을 고려하였으나,
앞자리가 0인 경우의 처리 일관성이 떨어져서 substr을 사용하는 방식 채용
*/

string clockgear[4];

void getClock(void) {
	for (int i = 0; i < 4; i++) cin >> clockgear[i];
}

void spinGear(int cNum, int dir) {
	string& s = clockgear[cNum];
	if (dir == 1) {
		s = s.back() + s.substr(0, 7);
	} else {
		s = s.substr(1) + s.front();
	}
}
void spinClock(int cNum, int dir) {
	int rotDir[4] = { 0, 0, 0, 0 };
    rotDir[cNum] = dir;

    // 1. 회전 전 상태 기준으로 왼쪽 연쇄 방향 결정
    for (int i = cNum - 1; i >= 0; i--) {
        if (clockgear[i][2] == clockgear[i + 1][6]) break;
		rotDir[i] = -rotDir[i + 1];
    }

    // 2. 회전 전 상태 기준으로 오른쪽 연쇄 방향 결정
    for (int i = cNum + 1; i < 4; i++) {
        if (clockgear[i - 1][2] == clockgear[i][6]) break;
		rotDir[i] = -rotDir[i - 1];
    }

    for (int i = 0; i < 4; i++) {
        if (rotDir[i] != 0) spinGear(i, rotDir[i]);
    }
	// spinGear(cNum, dir);

	// int tempDir = dir;
	// for (int i = cNum - 1; i >= 0; i--) {
	// 	if (clockgear[i][2] != clockgear[i + 1][6]) break;
	// 	tempDir *= -1;
	// 	spinGear(i, tempDir);
	// }
	// tempDir = dir;
	// for (int i = cNum + 1; i < 4; i++) {
	// 	if (clockgear[i - 1][2] != clockgear[i][6]) break;
	// 	tempDir *= -1;
	// 	spinGear(i, tempDir);
	// }
}

int clockValue() {
	int result = 0;
	for (int i = 0; i < 4; i++) {
		if (clockgear[i][0] == '1') result |= (1 << i);
	}
	return result;
}

int main(void) {
	getClock();

	int K, cNum, dir;
	cin >> K;

	while (K--) {
		cin >> cNum >> dir;
		spinClock(--cNum, dir);
	}
	cout << clockValue();
	return 0;
}
