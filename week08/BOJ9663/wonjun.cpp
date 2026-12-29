#include <iostream>
#include <vector>

using namespace std;

/*
핵심 로직: 1 ~ N까지의 숫자의 정렬로 생각하여, vector<int>의 각 숫자 갱신마다 queen의 가능여부 확인
이후 N번째 자리까지 배치에 성공하면 result++ 하였다.

선택 근거: N*N을 하고 각 자리를 확인하는 방식은 n개의 퀸 이외에 불필요한 n x (n-1)의 공간을 생성하게 된다.

*/
int N;

// i번째 퀸이 이전의 퀸들을 공격할수 있는지 확인
// i번째 퀸이 yi에 있으면, i+x, yi+x, i-x, yi + x는 공격범위
// => j번째 퀸이 yj에 있을때, j - i= x, yj - yi=x면 공격범위
bool isValidQueen(int i, const vector<int>& board) {
	int yi = board[i];
	int yj;
	for (int j = 0; j < i; j++) {
		yj = board[j];
		if ((yi == yj) || (j - i == yi -yj) || (i - j == yi - yj) ) return false;
	}
	return true;
}

// boar의 i번째 자리 생성
void setBoard(int i, vector<int> board, int& result) {
	if (i == N) {
		result++;
		return;
	}

	for (int j = 0; j < N; j++) {
		board[i] = j;
		if (!isValidQueen(i, board)) continue;
		setBoard(i + 1, board, result);
	}
}

int Nqueen(void) {
	int result = 0;
	vector<int> board (N, 0);
	setBoard(0, board, result);
	return result;
}

int main(void) {
	cin >> N;
	cout << Nqueen();
}
