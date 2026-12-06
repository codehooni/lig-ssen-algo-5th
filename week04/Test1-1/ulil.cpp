#include <string>
#include <vector>
#include <cstring>

using namespace std;
//1. 핵심 로직: (행, 열, 지금까지 쓴 재밍 횟수)를 하나의 상태로 보고 BFS를 돌린다.
//              상하좌우로 한 칸씩 움직이고, 격자 밖이나 건물(#)이면 못 간다.
//              레이더(R) 칸에 들어가면 재밍 횟수를 1 늘리고, k를 넘으면 못 간다.
//              E에 처음 도착했을 때의 이동 횟수가 최소이고, 끝까지 못 가면 -1을 돌려준다.
//2. 선택 근거: 한 번 이동할 때마다 횟수가 1씩 늘어서, 가까운 곳부터 퍼지는 BFS로 최소 이동 횟수를 구할 수 있다.
//              같은 칸이라도 재밍을 몇 번 썼는지에 따라 앞으로 갈 수 있는 곳이 달라서, 방문 기록을 3차원 dist[r][c][j]로 나눴다.
//              재밍을 덜 쓰고 오는 길이 더 멀 수 있으니, 칸만 보고 방문 처리하면 답을 놓친다.
//              n, m이 100 이하이고 k가 10 이하라 상태가 최대 100 x 100 x 11개뿐이어서 충분히 빠르다.
//3. 시간 복잡도: O(N x M x K)

#define MAX_N (100+2)
#define MAX_K (10+1)
int N, M, K;
int dist[MAX_N][MAX_N][MAX_K];   // dist[r][c][j] = 재밍을 j번 쓰고 (r, c)에 왔을 때 최소 이동 횟수, -1이면 아직 안 옴

typedef struct _node {
	int r, c, j;
} node;
node Queue[MAX_N * MAX_N * MAX_K];
int front, rear;

int dr[] = { -1, 1, 0, 0 };      // 상하좌우
int dc[] = { 0, 0, -1, 1 };

int solution(vector<string> field, int k) {
	N = field.size();
	M = field[0].size();
	K = k;
	memset(dist, -1, sizeof(dist));

	front = rear = 0;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < M; j++) {
			if (field[i][j] == 'S') {
				Queue[rear++] = { i, j, 0 };
				dist[i][j][0] = 0;
			}
		}
	}

	while (front != rear) {
		node curr = Queue[front++];
		if (field[curr.r][curr.c] == 'E') return dist[curr.r][curr.c][curr.j];   // BFS라 처음 도착한 게 최소

		for (int d = 0; d < 4; d++) {
			int nr = curr.r + dr[d];
			int nc = curr.c + dc[d];
			if (nr < 0 || nr >= N || nc < 0 || nc >= M) continue;   // 격자 밖
			if (field[nr][nc] == '#') continue;                      // 건물

			int nj = curr.j;
			if (field[nr][nc] == 'R') nj++;                          // 레이더 칸에 들어가면 재밍 1회
			if (nj > K) continue;                                     // 재밍 횟수 초과
			if (dist[nr][nc][nj] != -1) continue;                     // 같은 상태로 이미 방문

			dist[nr][nc][nj] = dist[curr.r][curr.c][curr.j] + 1;
			Queue[rear++] = { nr, nc, nj };
		}
	}
	return -1;
}
