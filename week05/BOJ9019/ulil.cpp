#include <bits/stdc++.h>
using namespace std;
//1. 핵심 로직: 0~9999 숫자 하나를 칸으로, 명령어 D, S, L, R 하나를 한 칸 이동으로 보고 A에서 B까지 BFS를 돌린다.
//              숫자를 꺼내 네 명령어를 적용한 결과 중 처음 온 숫자는 큐에 넣고,
//              prevNum에 어느 숫자에서 왔는지, how에 어떤 명령어로 왔는지를 적어 둔다.
//              B를 꺼내면 BFS를 멈추고, B에서 prevNum을 따라 A까지 거꾸로 가며 명령어를 모은다.
//              거꾸로 모았으므로 마지막에 reverse로 뒤집어 출력한다.
//              L은 (n % 1000) * 10 + n / 1000, R은 (n % 10) * 1000 + n / 10으로 자릿수를 회전시킨다.
//2. 선택 근거: 명령어 하나가 모두 1번이고 최소 명령어 수를 구하므로, 처음 도착한 순간이 최소인 BFS를 썼다.
//              숫자가 0~9999뿐이라 상태가 최대 10,000개여서 테스트 케이스가 여러 개여도 충분히 빠르다.
//              명령어 문자열을 큐에 같이 넣으면 넣을 때마다 문자열을 복사해서 느려지므로,
//              숫자마다 직전 숫자와 명령어 한 글자만 적어 두고 마지막에 한 번만 따라가 순서를 만들었다.
//              테스트 케이스마다 BFS를 새로 해야 해서 prevNum을 매번 memset으로 -1로 초기화했다.
//3. 시간 복잡도: O(T x 10000) (테스트 케이스마다 숫자 10,000개 x 명령어 4개)

#define MAX_V 10000
int prevNum[MAX_V]; // prevNum[v] = v가 되기 직전의 숫자, -1이면 아직 안 옴
char how[MAX_V]; // how[v] = 직전 숫자에서 v로 올 때 쓴 명령어 (D, S, L, R)
int Queue[MAX_V]; // 숫자마다 한 번씩만 들어가므로 10000개면 충분
int front, rear;

char cmd[4] = { 'D', 'S', 'L', 'R' };

// 명령어 i를 n에 적용한 결과
int apply(int n, int i) {
	if (i == 0) return (n * 2) % 10000; // D: 두 배, 10000으로 나눈 나머지
	if (i == 1) return (n == 0) ? 9999 : n - 1; // S: 1 빼기, 0이면 9999
	if (i == 2) return (n % 1000) * 10 + n / 1000; // L: d1d2d3d4 → d2d3d4d1
	return (n % 10) * 1000 + n / 10; // R: d1d2d3d4 → d4d1d2d3
}

int main(void) {
	int T;
	cin >> T;
	while (T--) {
		int A, B;
		cin >> A >> B;

		memset(prevNum, -1, sizeof(prevNum)); // 테스트 케이스마다 초기화
		front = rear = 0;
		Queue[rear++] = A;
		prevNum[A] = A; // 출발점 표시 (자기 자신)

		while (front != rear) {
			int curr = Queue[front++];
			if (curr == B) break; // BFS라 처음 도착한 게 최소

			for (int i = 0; i < 4; i++) {
				int nx = apply(curr, i);
				if (prevNum[nx] != -1) continue; // 이미 온 숫자
				prevNum[nx] = curr; // 어디서 왔는지
				how[nx] = cmd[i]; // 어떤 명령어로 왔는지
				Queue[rear++] = nx;
			}
		}

		// B에서 A까지 거꾸로 따라가며 명령어 모으기
		string answer = "";
		for (int v = B; v != A; v = prevNum[v]) {
			answer += how[v];
		}
		reverse(answer.begin(), answer.end()); // 거꾸로 모았으므로 뒤집기
		cout << answer << "\n";
	}
	return 0;
}
