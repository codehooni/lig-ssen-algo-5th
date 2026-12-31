#include <iostream>

/*
핵심로직 : DFS백트래킹 이용하여 행,열,대각선 체크하며 퀸 배치, 만약 겹치면 이전으로 돌아가서 다른열에 배치하는과정을
            반복하며 카운팅
사용근거 : 이전에 Nqueen문제 수업때했던 코드 참고해서 풀었습니다...
시간복잡도 : O(N!)

*/


#define MAX_N 15
int N;
int cnt;                  // 결과 저장
bool col[MAX_N];          // col[열] : 같은 열에 퀸이 있는지
bool d_left[MAX_N * 2];   // d_left[N + 행 - 열] : 좌상향(↖) 대각선
bool d_right[MAX_N * 2];  // d_right[행 + 열] : 우상향(↗) 대각선

void DFS(int R) {
    if (R > N) {
        ++cnt;
        return;
    }

    for (int c = 0; c < N; ++c) {

        if (col[c] || d_left[N + R - c] || d_right[R + c]) continue;

        col[c] = d_left[N + R - c] = d_right[R + c] = true;
        DFS(R + 1);
        col[c] = d_left[N + R - c] = d_right[R + c] = false;
    }
}

int main() {
    std::cin >> N;
    DFS(1);
    std::cout << cnt << '\n';
    return 0;
}