#include <bits/stdc++.h>
using namespace std;
//1. 핵심 로직: 퀸은 가로로도 공격하므로 한 줄(행)에 퀸을 하나씩만 놓는다. dfs(row)는 row번 줄에 퀸을 놓는 함수다.
//              row번 줄의 모든 칸 c를 차례로 보면서, 그 칸의 세로줄(col[c]), 좌상향 대각선(d_left[row - c + N - 1]), 우상향 대각선(d_right[row + c]) 중
//              하나라도 이미 퀸이 있으면 공격받으므로 건너뛴다.
//              놓을 수 있으면 세 곳에 1을 표시하고 다음 줄 dfs(row + 1)로 내려가며, 돌아오면 다시 0으로 되돌려 다른 칸을 시도한다.
//              N개 줄에 모두 놓으면(row == N) 방법 하나가 완성된 것이므로 answer를 1 늘린다.
//2. 선택 근거: 모든 칸 조합을 다 해 보면 너무 많아서, 한 줄에 하나씩 놓으면서 공격받는 칸은 바로 건너뛰는 백트래킹을 썼다.
//              안 되는 칸에서 더 내려가지 않아 경우의 수가 크게 줄어든다.
//              공격 여부를 판 전체를 훑어서 확인하면 느리기 때문에, 세로줄과 두 대각선마다 퀸이 있는지 배열에 표시해 두고 한 번에 확인했다.
//              좌상향 대각선은 한 칸 갈 때 행과 열이 같이 바뀌어 row - c가 그대로이고, 우상향 대각선은 행과 열이 반대로 바뀌어 row + c가 그대로여서 이 값을 대각선 번호로 썼다.
//              row - c는 -(N - 1)까지 음수가 나오므로, 배열 칸 번호로 쓰기 위해 N - 1을 더해 0부터 시작하게 했다.
//3. 시간 복잡도: O(N!) (첫 줄은 N칸, 다음 줄은 많아야 N - 1칸...처럼 줄마다 후보가 줄어들며, 가지치기로 실제로는 훨씬 적게 탐색)

int N;
int answer = 0;
int col[15];
int d_left[30];
int d_right[30];

void dfs(int row){
    if(row == N){
        answer++;
        return;
    }
    for(int c = 0; c < N; c++){
        if(col[c] || d_left[row - c + N - 1] || d_right[row + c]) continue;

        col[c] = d_left[row - c + N - 1] = d_right[row + c] = 1;
        dfs(row + 1);
        col[c] = d_left[row - c + N - 1] = d_right[row + c] = 0;
    }
}

int main(void){
    cin >> N;
    dfs(0);
    cout << answer << "\n";
    return 0;
}
