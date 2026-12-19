#include <iostream>
#include <sstream>
#include <cstdio>
#include <cstring>

using namespace std;

/*
    시간 복잡도: O(N * M)
    접근 방식 및 선택 근거: 반시계 방향으로 회전하며 청소하지 않은 칸 탐색을 반복하므로 dfs를 적용하면 되겠다고 판단
    핵심 로직:
        1. 경계값 검사를 생략하기 위해 상하좌우 패딩을 포함한 맵 생성
        2. 반시계 회전을 인덱스 증가로 처리하기 위해 방향 인덱스 재매핑
        3. dfs를 수행하여 현재 위치를 청소하고 반시계 방향으로 청소되지 않은 칸을 탐색해 청소 반복
        4. 인접한 모든 칸이 청소 불가능하다면 뒤에 칸이 벽인지 검사해 후진하거나 종료
*/

#define MAX_N 52
#define MAX_M 52

const int dy[] = { -1, 0, 1, 0 }; // 북 서 남 동, +1로 반시계 회전
const int dx[] = { 0, -1, 0, 1 };
const int toIdx[] = { 0, 3, 2, 1 };

int N, M;
int sy, sx, sd;
char board[MAX_N][MAX_M];

void input_data() {
	string tmp;
	char ch;

	cin >> N >> M;
	cin >> sy >> sx >> sd;
	
	getchar();
	memset(board, '1', sizeof(board));

	for (int i = 1; i <= N; i++) {
		getline(cin, tmp);
		stringstream ss(tmp);
		int j = 1;
		while (ss >> ch) board[i][j++] = ch;
	}

	sy++;
	sx++;
	sd = toIdx[sd];
}

int dfs(int y, int x, int curr) {
	board[y][x] = 'X'; // 현재 위치 청소 처리

	for (int i = 1; i <= 4; i++) {
		int next = (curr + i) % 4;
		int ny = y + dy[next];
		int nx = x + dx[next];
		if (board[ny][nx] == '0') return 1 + dfs(ny, nx, next); // 1은 다음 칸의 청소를 의미
	}

	int back = (curr + 2) % 4;
	int by = y + dy[back];
	int bx = x + dx[back];
	if (board[by][bx] == 'X') return dfs(by, bx, curr);
	return 1; // 뒤에 벽이 있는 경우, 시작칸을 카운트하지 않았기 때문에 1을 반환해 카운트
}

int main(void) {
	input_data();
	cout << dfs(sy, sx, sd) << endl;
	return 0;
}