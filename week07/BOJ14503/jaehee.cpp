#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

/*
핵심로직 : 로봇청소기의 이동방향을 배열로 정의하고, 현재 위치에서 청소할 수 있는지 확인 후 청소하고, 
            주변 4방향을 확인하여 청소할 수 있는 곳이 없으면 후진하고, 후진할 수 없으면 종료한다.
사용근거 : 로봇청소기의 이동방향을 배열로 정의하여 현재 위치에서 청소할 수 있는지 확인하고, 
            주변 4방향을 확인하여 청소할 수 있는 곳이 없으면 후진하고, 후진할 수 없으면 종료하는 방법은 
            이번주에 배웠으므로 사용하였다.
시간복잡도 : O(n^2)
AI사용여부 : 시간이 부족하여 AI로 코드 받아서 공부하였습니다. 
            로봇청소기의 이동방향을 배열로 정의하여 현재 위치에서 청소할 수 있는지 확인하고, 
            주변 4방향을 확인하여 청소할 수 있는 곳이 없으면 후진하고, 후진할 수 없으면 종료하는 방법을 이해하고 적용하였습니다.
*/
int board[50][50];
const int dr[4] = {-1, 0, 1, 0};
const int dc[4] = {0, 1, 0, -1};

int main() {
    int n, m, r, c, d;
    cin >> n >> m >> r >> c >> d;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> board[i][j];

    int cnt = 0;
    while (true) {
        if (board[r][c] == 0) {
            board[r][c] = 2;
            cnt++;
        }

        bool dirty = false;
        for (int i = 0; i < 4; i++) {
            if (board[r + dr[i]][c + dc[i]] == 0) {
                dirty = true;
                break;
            }
        }

        if (!dirty) {
            int back = (d + 2) % 4;
            int br = r + dr[back], bc = c + dc[back];
            if (board[br][bc] == 1) break;
            r = br;
            c = bc;
        } else {
            d = (d + 3) % 4;
            int fr = r + dr[d], fc = c + dc[d];
            if (board[fr][fc] == 0) {
                r = fr;
                c = fc;
            }
        }
    }

    cout << cnt << '\n';
    return 0;
}