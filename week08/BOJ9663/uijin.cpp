#include <iostream>
using namespace std;

// 접근 과정 : 
// 1. 각 행에 퀸을 하나씩 배치하며 재귀 탐색을 진행한다.
// 2. 배치 가능한 위치에 퀸을 배치한 뒤 다음 행을 탐색한다.
//    같은 열 또는 대각선에 이미 퀸이 배치되어 있다면 해당 위치를 탐색 대상에서 제외한다.
// 3. 재귀 탐색이 종료되면 기존 배치 상태를 복원한다.
// 4. N개의 퀸을 모두 배치한 경우 cnt를 1 증가시킨다.
// 자료 구조 : 각 열과 대각선의 퀸 배치 여부를 기록하기 위해 bool 배열 사용.
// 시간 복잡도 : O(N*N!)

#define MAX_N (15+2)
int N;
int cnt = 0;
bool col[MAX_N] = {};
bool d_left[2 * MAX_N] = {};  // N + 행 - 열
bool d_right[2 * MAX_N] = {};  // 행 + 열

void QueenDFS(int R) {
    if (R > N) {
        cnt++;
        return;
    }

    for (int i = 1;i <= N;i++) {
        if (col[i] || d_left[N + R - i] || d_right[R + i]) {
            continue;
        }
        col[i] = 1;
        d_left[N + R - i] = 1;
        d_right[R + i] = 1;

        QueenDFS(R + 1);

        col[i] = 0;
        d_left[N + R - i] = 0;
        d_right[R + i] = 0;
    }

}

int main() {
    cin >> N;
    QueenDFS(1);

    cout << cnt;
    return 0;
}