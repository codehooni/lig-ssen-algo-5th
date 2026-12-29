/*

0. 선택근거
- N ≤ 15로 작고, 가능한 배치의 수를 모두 세야 함 → 완전탐색
- 놓는 도중에 이미 공격받는 칸인지 알 수 있음 → 가지치기 가능 → 백트래킹
- 한 행에 퀸은 하나뿐 → 행 단위로 재귀

1. 아이디어
- 행 순서대로 말을 열을 순회하며 놓는다.
- 말을 놓으면 놓을 수 없는 자리를 1 증가한다.
- 다음 행에서 board == 0인 곳에 말을 놓는다.
- 마지막 행에서 말을 놓을 수 있으면 cnt를 1 증가한다.
- 위 과정을 첫번째 행에서 모든 열에 대해 수행할 때까지 반복한다

2. 시간복잡도
- O(N!); N ≤ 15
    - 최악: 1,307,674,368,000(약 1.3조)
    - 가지치기로 실제로는 약 1.7억

3. 자료구조
- board: vector<vector<int>>

*/

#define VERSION 2

// 첫 풀이
#if VERSION == 0

#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> board(15 + 2, vector<int>(15 + 2));
int n;
int cnt = 0;

void back(int r) {
    if(r == n + 1) {
        cnt++;
        return;
    } 

    for(int c = 1; c <= n; c++) {
        if(board[r][c] == 0) {
            for(int i = 1; i <= n; i++) board[r][i]++, board[i][c]++;
            for(int nr = r, nc = c; nr <= n && nc <= n; nr++, nc++) board[nr][nc]++;
            for(int nr = r, nc = c; nr <= n && nc >= 1; nr++, nc--) board[nr][nc]++;
            back(r + 1);
            for(int i = 1; i <= n; i++) board[r][i]--, board[i][c]--;
            for(int nr = r, nc = c; nr <= n && nc <= n; nr++, nc++) board[nr][nc]--;
            for(int nr = r, nc = c; nr <= n && nc >= 1; nr++, nc--) board[nr][nc]--;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    back(1);

    cout << cnt;

    return 0;
}

#endif

#if VERSION == 1

#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> board(15 + 2, vector<int>(15 + 2));
int n;
int cnt = 0;

void mask(int r, int c, int d) {
    for(int i = 1; r + i <= n; i++) {
        board[r + i][c] += d;
        if(c + i <= n) board[r + i][c + i] += d;
        if(c - i >= 1) board[r + i][c - i] += d;
    }
}

void back(int r) {
    if(r == n + 1) { cnt++; return; } 

    for(int c = 1; c <= n; c++) {
        if(board[r][c]) continue;
        mask(r, c, 1);
        back(r + 1);
        mask(r, c, -1);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    back(1);
    cout << cnt;

    return 0;
}

#endif

#if VERSION == 2

#include <iostream>

using namespace std;

int n, cnt = 0;

void back(int r, int col, int d1, int d2) {
    if(r == n) { cnt++; return; }
    for(int c = 0; c < n; c++) {
        int b = 1 << c;
        if((col | d1 | d2) & b) continue;
        back(r + 1, col | b, (d1 | b) << 1, (d2 | b) >> 1);
    }
}

int main() {
    cin >> n;
    back(0, 0, 0, 0);
    cout << cnt;
}

#endif