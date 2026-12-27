#include <iostream>
#include <vector>
using namespace std;

/*

핵심 로직
index는 행이고 i는 열이다. 해당 열이랑 양쪽 대각선에 퀸이 없으면 퀸을 놓고 다음 행으로 넘어간다.
dfs가 끝나면 체크했던 세 곳을 다시 false로 바꿔준다.
index가 n이 되면 퀸을 n개 다 놓은 거니 result를 1 증가시킨다.

선택 근거
퀸을 같은 행에 두 개 놓을 수 없으니 한 행에 하나씩 놓으면 행은 따로 확인할 필요가 없다.
대각선도 열처럼 배열 하나로 확인할 수 있는데, (0, 2), (1, 1), (2, 0)을 보면 행과 열의 합이 전부 2이다.
반대 방향은 행에서 열을 뺀 값이 같다. 근데 (0, 2)처럼 빼면 음수가 나오는 경우가 있어서
가장 작은 값인 0 - (n - 1)이 0이 되도록 n - 1을 더해줬다.

시간 복잡도
첫 행에서 열을 n개 고를 수 있고 다음 행부터는 이미 고른 열을 하나씩 제외한다.
대각선에 걸리는 경우를 빼고 넉넉하게 잡으면 탐색하는 상태가 O(n!)개이고
각 상태에서 열을 n개씩 확인하므로 O(n * n!)이다.

AI 활용
글 정리에 도움을 받았다.

*/

int result = 0;

vector<bool> col;
vector<bool> mainDiagonal;
vector<bool> antiDiagonal;
int n;
void dfs(int index)
{
    if (index == n)
    {
        result++;
        return;
    }

    for (int i = 0; i < n; i++)
    {
        if (col[i] || mainDiagonal[i + index] || antiDiagonal[index - i + n - 1])
            continue;
        col[i] = true;
        mainDiagonal[i + index] = true;
        antiDiagonal[index - i + n - 1] = true;
        dfs(index + 1);
        col[i] = false;
        mainDiagonal[i + index] = false;
        antiDiagonal[index - i + n - 1] = false;
    }
}

int main(void)
{
    cin >> n;

    col.resize(n);
    mainDiagonal.resize(2 * n - 1);
    antiDiagonal.resize(2 * n - 1);

    dfs(0);
    cout << result;
}
