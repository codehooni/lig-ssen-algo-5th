#include <bits/stdc++.h>

using namespace std;
//1. 핵심 로직: 숫자 하나를 칸으로, 연산 한 번을 한 칸 이동으로 보고 x에서 y까지 BFS를 돌린다.
//              큐에서 숫자를 꺼내 y면 그때까지의 연산 횟수를 반환한다.
//              아니면 curr + n, curr * 2, curr * 3 세 숫자를 만들고,
//              y보다 크거나 이미 방문한 숫자는 버리고, 나머지는 횟수 + 1을 기록해 큐에 넣는다.
//              큐가 빌 때까지 y를 못 만나면 만들 수 없는 것이므로 -1을 반환한다.
//2. 선택 근거:  최소 횟수를 구하는 문제라, 가까운 것부터 보는 BFS를 썼다.
//              BFS는 처음 y에 도착한 순간이 최소 횟수이고, DFS는 먼 길로 먼저 도착할 수 있어 최소를 보장하지 못한다.
//              dist 배열 하나로 방문 여부(-1이면 안 옴)와 최소 횟수를 같이 기록했다.
//              전역 배열이라 테스트마다 값이 남아 있어서 memset으로 매번 -1로 초기화했다.
//3. 시간 복잡도: O(y) (숫자마다 큐에 많아야 한 번 들어간다)

#define MAX_Y (1000000+1)
int dist[MAX_Y];
int Queue[MAX_Y];
int front, rear;

int solution(int x, int y, int n) {
    memset(dist, -1, sizeof(dist));
    front = rear = 0;

    Queue[rear++] = x;
    dist[x] = 0;

    while (front != rear) {
        int curr = Queue[front++];
        if (curr == y) return dist[curr];

        int next[3] = { curr + n, curr * 2, curr * 3 };
        for (int i = 0; i < 3; i++) {
            int nx = next[i];
            if (nx > y) continue;
            if (dist[nx] != -1) continue;
            dist[nx] = dist[curr] + 1;
            Queue[rear++] = nx;
        }
    }
    return -1;
}
