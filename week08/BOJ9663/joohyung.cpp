#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
using namespace std;
// 알고리즘: 백트랙킹  + DFS
// 직관: 소영 강사님 때의 풀이를 기억하여 그대로 활용하였습니다
// 시간복잡도: O(N! * N)
int N;
vector<bool> col_visited; // 특정 열을 방분했는지 처리함
vector<bool> updiag_visited; // 오른쪽 상단으로 올라가는 대각선의 방문 여부를 기록하는 배열
vector<bool> lowdiag_visited; // 오른쪽 하단으로 내려가는 대각선의 방문 여부를 기록하는 배열

int answer = 0;
void DFS(int &depth) {
	if (depth == N) {
		answer++;
		return;
	}

	for (int i = 0; i < N; i++) {
		int col_idx = i;
		int row_idx = depth;

		int low_diag_index = row_idx - col_idx + N; // 밑으로 내려가는 대각선 index
		int up_diag_index = row_idx + col_idx; // 위로 올라가는 대각선 index

		if (!col_visited[col_idx] && !updiag_visited[up_diag_index] && !lowdiag_visited[low_diag_index]) {
			col_visited[col_idx] = true;
			updiag_visited[up_diag_index] = true;
			lowdiag_visited[low_diag_index] = true;
			depth++;

			DFS(depth);

			depth--;
			col_visited[col_idx] = false;
			updiag_visited[up_diag_index] = false;
			lowdiag_visited[low_diag_index] = false;
		}
	}
}
int main() {
	//freopen("")
	cin >> N;
	//N = 8;
    // Step 1: visited 배열 초기화
	col_visited.resize(N, false); 
	updiag_visited.resize(2 * N, false);
	lowdiag_visited.resize(2 * N, false);
	int depth = 0;
	DFS(depth);

	cout << answer << endl;
}