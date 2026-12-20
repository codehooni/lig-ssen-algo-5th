#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>

#define MAX (50)
using namespace std;
// 알고리즘: 단순 구현 및 재귀적 호출
// 시간복잡도: O(N*M)
// 풀이 방법: 문제 설명란에 있는 단계에 맞게 재귀적 함수 호출
// 
int dr[] = { -1,0,1,0 };// 북 동 남 서
int dc[] = { 0,1,0,-1 }; // 북 동 남 서

struct Robot { // 로봇 구조체
	int r, c, dir;
};

int N, M; // 행과 열의 개수

int arr[MAX][MAX]; // 입력으로 받는 배열 
bool washed[MAX][MAX] = { false }; // 청소 했는지를 나타내는 배열
Robot robot; // 유일란 로봇

void input_data() {
	cin >> N >> M;

	cin >> robot.r >> robot.c >> robot.dir;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	string tmp;
	
	for (int i = 0; i < N; i++) {
		getline(cin, tmp);
		// stringstream ss(tmp);
		if (!tmp.empty() && tmp.back() == '\r') {
			tmp.pop_back(); // CRLF(\r\n) 환경 방어
		}
		for (int j = 0; j < M; j++) {
			arr[i][j]=tmp[2*(j)]-'0';
		}
	}
}

void Solution(int & cnt) {
	if (washed[robot.r][robot.c] == false) { // 1. 현재 칸이 아직 청소되지 않은 경우, 현재 칸을 청소한다
		washed[robot.r][robot.c] = true;
		cnt += 1;
	}

	bool found = false;

	int nr, nc;

	// 주변에 청소되지 않은 빈 칸을 찾는다
	for (int i = 0; i < 4; i++) {
		 nr = robot.r + dr[i];
		 nc = robot.c + dc[i];
		if (nr < 0 || nr >= N || nc < 0 || nc >= M || arr[nr][nc]) continue;

		if (washed[nr][nc]==false) {
			found = true;
			break;
		}
	}

	if (!found) {// 2. 현재 칸의 주변 4칸 중 청소되지 않은 빈 칸이 없는 경우
		nr = robot.r - dr[robot.dir];
		nc = robot.c - dc[robot.dir];
		if (nr < 0 || nr >= N || nc < 0 || nc >= M || arr[nr][nc]) {
			cout << cnt << '\n';
			return;
		}
		robot.r = nr;
		robot.c = nc;

		Solution(cnt);
	}

	else {
		robot.dir = (robot.dir + 3) % 4;
		nr = robot.r + dr[robot.dir], nc = robot.c + dc[robot.dir];
		if (washed[nr][nc]==false && arr[nr][nc]==0) {
			robot.r = nr, robot.c = nc;
		}
		Solution(cnt);
	}
}
int main() {
	// freopen("백준14503.txt", "r", stdin);
	input_data();

	int cnt=0;
	Solution(cnt);
    return 0;
}