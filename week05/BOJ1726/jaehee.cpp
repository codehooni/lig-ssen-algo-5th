#include<iostream>
#include<vector>
#include<queue>

using namespace std;


//동:1 서:2 남:3 북:4
//L >> 1-4-2-3
//R >> 1-3-2-4

/*
핵심로직 : 원래 BFS라면 상/하/좌/우 즉 북/동/남/서로 +1-1햇을건데,,
            현재는 그걸 따로해야되는 상황.
            방향 4방향 돌려보고 Go돌리고 반복,
            그럼 최대 3까지 Go반복문 돌리고를 반복함
            방향 전환은 4방향을 돌리는 대신, 현재 위치에서의 왼쪽,오른쪽의 방향 번호를 배열로 만들어
            왼쪽,오른쪽 회전에 카운트를 하는 식으로 하였습니다.
사용근거 : 격자에 최단거리라 BFS쓰는거 란걸 알았음.
            하지만 이번주의 DSLR처럼 함수를 만들어야 되는 줄알았는데, 함수를 만드니까 파라미터를 매번 넘겨주는게
            머리가 너무 아파서 그냥 main에 다 넣어서 만들었습니다.
시간복잡도 : O(n^2)
AI사용여부 : 맨처음엔 방향 전환반복문 안에 전진 반복문을 넣은 3중반복문 형태로 짰었습니다.(최대 100*100이고, 많이돌아도 120000번이라)
            그런데 중간에 방향전환에서 180도 회전할 때랑. BFS내의 자잘한 오류가 자꾸 나와서 AI를 사용하여 도움받아 풀었습니다.
            맨 처음엔 방향전환을 1~4까지 반복문을 돌려서 짰는데, 그러다 보니 180도 회전할때도 카운팅을 1만 하여
            샘플을 돌릴땐 잘 나오지만, 다른경우 안되는 경우가 있었습니다.
            또한 맨 처음 짠 코드인 3중반복문 형태에선 같은 방향을 전진할때 겹쳐서 방문이 중복되는 실수가 있었고,
            해당 오류를 찾지못해 AI를 통해 찾아내었습니다.
            그래도 BFS전체 흐름자체는 큐랑 방문에 넣고시작,->조건에 맞게 이동->방문 및 방해 확인-> 큐에 넣고 반복
            을 이전보다 이해하였으며, 구현은 계속 연습해봐야 할것 같다는 생각입니다.


*/
struct loc {
	int r;
	int c;
	int dir;
};

int main() {
	int m = 0, n = 0;
	int sr, sc, sd, er, ec, ed;
	cin >> m >> n;
	vector<vector<int>>factory(m + 1, vector<int>(n + 1));
	vector<vector<vector<int>>>visited(m + 1, vector<vector<int>>(n + 1, vector<int>(5)));
	for (int i = 1; i <= m; ++i) {
		for (int j = 1; j <= n; ++j) {
			cin >> factory[i][j];

		}
	}
	cin >> sr >> sc >> sd >> er >> ec >> ed;

	queue<loc>q;
	vector<vector<vector<int>>>cnt(m + 1, vector<vector<int>>(n + 1, vector<int>(5)));

	visited[sr][sc][sd] = 1;
	q.push({ sr,sc,sd });
	loc now;
	loc next;
	while (!q.empty()) {
		now = q.front();
		next = { 0,0,0 };
		q.pop();
		if (now.r == er && now.c == ec && now.dir == ed) {
			cout << cnt[now.r][now.c][now.dir];
			break;
		}
		int L[5] = { 0, 4, 3, 1, 2 };
		int R[5] = { 0, 3, 4, 2, 1 };
		int dir[2] = { L[now.dir],R[now.dir] };
		for (int i = 0; i < 2; ++i) {
			next.dir = dir[i];
			if (visited[now.r][now.c][next.dir] == 1)continue;
			visited[now.r][now.c][next.dir] = 1;
			q.push({ now.r,now.c,next.dir });
			cnt[now.r][now.c][next.dir] = cnt[now.r][now.c][now.dir] + 1;
		}
		for (int j = 1; j <= 3; ++j) {
			if (now.dir == 1) {
				next.r = now.r;
				next.c = now.c + j;
			}
			else if (now.dir == 2) {
				next.r = now.r;
				next.c = now.c - j;
			}
			else if (now.dir == 3) {
				next.r = now.r + j;
				next.c = now.c;
			}
			else if (now.dir == 4) {
				next.r = now.r - j;
				next.c = now.c;
			}

			if (next.r < 1 || next.r > m || next.c < 1 || next.c > n) continue;
			if (visited[next.r][next.c][now.dir] == 1)continue;
			if (factory[next.r][next.c] == 1)break;


			visited[next.r][next.c][now.dir] = 1;
			cnt[next.r][next.c][now.dir] = cnt[now.r][now.c][now.dir] + 1;
			q.push({ next.r,next.c,now.dir });
		}

		

	}

}
