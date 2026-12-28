#include <iostream>

using namespace std;

/*
    시간 복잡도: O(N!)보다 충분히 작음. (각 행, 열에 하나씩 놓는다면 최대 N!이지만, 대각선을 고려하면 가능한 수는 더 적다.)
    접근 방식 및 선택 근거:
        퀸을 놓을 수 있는 칸이 한정적이기 때문에 완전 탐색으로 각 행마다 말을 하나씩 놓으며 N개를 놓는 경우의 수를 구하겠다고 생각함
    핵심 로직:
        1. 현재 열과 우대각선, 좌대각선을 검사하며 각 행에 퀸을 하나씩 놓고 dfs를 진행한다. 
        2. 퀸을 N개 놓는 경우마다 카운트를 1씩 추가한다.
*/

int N;

bool isOn(int bits, int bit) {
	return bits & (1 << bit);
}

int bits(int bitset, int bit) {
	return bitset | (1 << bit);
}

int dfs(int r, int cols, int diagR, int diagL) {
	if (r == N) return 1;

	int cnt = 0;

	for (int c = 0; c < N; c++) {
		if (isOn(cols, c) || // check col
			isOn(diagR, r + c) || // check diag right
			isOn(diagL, N + r - c) // check diag left
		) continue;
		cnt += dfs(r + 1, bits(cols, c), bits(diagR, r + c), bits(diagL, N + r - c));
	}

	return cnt;
}

int main(void) {
	cin >> N;
	cout << dfs(0, 0, 0, 0) << endl;
	return 0;
}