#include <bits/stdc++.h>
using namespace std;
//1. 핵심 로직: (행, 열, 바라보는 방향)을 하나의 상태로 보고 BFS를 돌린다.
//              한 상태에서 할 수 있는 명령은 Go 1, Go 2, Go 3, 왼쪽 회전, 오른쪽 회전 다섯 가지이고, 모두 1번으로 센다.
//              Go k는 보고 있는 방향으로 k칸 앞을 계산하고, 판 밖이거나 막힌 칸(1)을 만나면 break로 더 멀리 가는 것을 멈춘다.
//              이미 방문한 상태면 그 칸만 넣지 않고 continue로 다음 k를 계속 본다.
//              회전은 위치는 그대로 두고 turnLeft, turnRight 표로 새 방향을 찾아 넣는다.
//              도착 칸과 도착 방향이 모두 같은 상태를 처음 꺼냈을 때의 명령 수를 출력한다.
//2. 선택 근거: 명령 하나가 모두 1번이고 최소 명령 수를 구하므로, 처음 도착한 순간이 최소인 BFS를 썼다.
//              같은 칸이라도 보고 있는 방향에 따라 다음에 갈 수 있는 곳이 달라서, 방문 기록을 dist[r][c][d] 3차원으로 나눴다.
//              앞 칸이 막히면 그 너머로 뛰어넘을 수 없어서 break를, 이미 방문했을 뿐이면 길은 뚫려 있어서 continue를 썼다.
//              방향 번호가 1 동, 2 서, 3 남, 4 북으로 정해져 있어서, 0번 칸을 비우고 이동량과 회전 결과를 배열로 미리 만들어 뒀다.
//              문제의 좌표가 1부터 시작해서 배열도 1번부터 써서 입력 좌표를 그대로 쓸 수 있게 했다.
//3. 시간 복잡도: O(M x N x 4) (상태가 최대 M x N x 4개이고, 상태마다 다음 후보가 5개)

#define MAX_N (100+2)
int M, N;
int arr[MAX_N][MAX_N];           // 0: 갈 수 있음, 1: 갈 수 없음
int dist[MAX_N][MAX_N][5];       // dist[r][c][d] = (r, c)에서 d 방향을 볼 때까지 최소 명령 수, -1이면 아직 안 옴

// 방향: 1 동, 2 서, 3 남, 4 북 (0번은 안 씀)
int dr[] = { 0, 0, 0, 1, -1 };
int dc[] = { 0, 1, -1, 0, 0 };
int turnLeft[]  = { 0, 4, 3, 1, 2 };   // 동→북, 서→남, 남→동, 북→서
int turnRight[] = { 0, 3, 4, 2, 1 };   // 동→남, 서→북, 남→서, 북→동

typedef struct _node {
	int r, c, d;
} node;
node Queue[MAX_N * MAX_N * 5];
int front, rear;

int main(void) {
	cin >> M >> N;
	for (int i = 1; i <= M; i++)
		for (int j = 1; j <= N; j++)
			cin >> arr[i][j];

	int sr, sc, sd, er, ec, ed;
	cin >> sr >> sc >> sd >> er >> ec >> ed;

	memset(dist, -1, sizeof(dist));
	front = rear = 0;
	Queue[rear++] = { sr, sc, sd };
	dist[sr][sc][sd] = 0;

	while (front != rear) {
		node curr = Queue[front++];
		int now = dist[curr.r][curr.c][curr.d];

		if (curr.r == er && curr.c == ec && curr.d == ed) {   // 도착 칸 + 도착 방향
			cout << now << "\n";
			return 0;
		}

		// 명령 1: Go k (k = 1, 2, 3)
		for (int k = 1; k <= 3; k++) {
			int nr = curr.r + dr[curr.d] * k;
			int nc = curr.c + dc[curr.d] * k;
			if (nr < 1 || nr > M || nc < 1 || nc > N) break;   // 판 밖이면 더 멀리도 못 감
			if (arr[nr][nc] == 1) break;                       // 막혔으면 뛰어넘을 수 없음
			if (dist[nr][nc][curr.d] != -1) continue;          // 이미 온 상태 (더 멀리는 볼 수 있음)
			dist[nr][nc][curr.d] = now + 1;
			Queue[rear++] = { nr, nc, curr.d };
		}

		// 명령 2: Turn left / Turn right
		int nd[2] = { turnLeft[curr.d], turnRight[curr.d] };
		for (int i = 0; i < 2; i++) {
			if (dist[curr.r][curr.c][nd[i]] != -1) continue;
			dist[curr.r][curr.c][nd[i]] = now + 1;
			Queue[rear++] = { curr.r, curr.c, nd[i] };
		}
	}
	return 0;
}
