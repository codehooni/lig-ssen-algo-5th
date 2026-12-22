#include <iostream>
#include <unordered_map>
#define MAX_N (14 + 2)

using namespace std;

/*
 1. 핵심 로직 : 완전 탐색을 진행하면서 불필요한 부분은 가지치기하는 백트래킹을 수행한다.
 2. 선택 근거
    1) 알고리즘
        a. 대표적인 백트래킹 문제이기도 했고, 숫자 범위가 크지 않아서 완전탐색을 선택했다.
    2) 자료구조
        a. 해시 -> 대각선 검사를 할 때, x, y의 합과 차의 횟수를 카운팅하기 위해 해시를 사용함 왜냐하면 x, y차는 음수가 될 수도 있기 때문이다.
        b. 정적 배열 -> 방문 배열을 최대 크기로 잡으면 되므로 정적 배열을 사용했다.
 3. 시간 복잡도 : O(N!) 보다는 적음
*/

/*
1. NxN 체스판 위에 퀸 N개를 서로 공격할 수 없게
2. N이 주어졌을 때, 퀸의 개수 구하기

전형적인 Backtracking 문제라 익히 들어왔다.
N -> 1 ~ 14
14*14 = 196

어떻게 검사를 할까?
DFS로 할당 해제

구체적으로 어떻게 할까?
1. 우선 1행에 퀸을 배치한다.
2. 2행에서 배치할 수 있는 위치를 탐색한다.
3. 있으면 3행을 탐색한다. (열이 겹치는 지, 대각선이 겹치는지를 봐야하는구나)
    1) 열이 겹치는지 -> 그냥 1 ~ N열 row_visited 만들어서
    2) 대각선이 겹치는지 -> 상승 대각선 : x, y의 합 -> 해시로 만들어서 검사해도 되나?
                       -> 하강 대각선 : x, y의 차 -> 해시로 만들어서 검사해도 되나?
*/

int n = 0;
int count = 0;

// 같은 열에 퀸이 있는지 검사하기 위함.
bool rowVisited[MAX_N] = { };
// 상승 대각선에 퀸이 있는지 검사하기 위함.
unordered_map<int, bool> rise;
// 하강 대각선에 퀸이 있는지 검사하기 위함.
unordered_map<int, bool> fall;

void Bfs(int depth)
{
    // 체스판이 전부 세팅이 되었다면
    if (depth > n)
    {
        ++count;
        return;
    }

    // 1열부터 n열까지 탐색
    for (int i = 1; i <= n; ++i)
    {
        if (rowVisited[i] || rise[depth + i] || fall[depth - i])
        {
            if (i == n) return;
            else continue;
        }

        rowVisited[i] = true;
        rise[depth + i] = true;
        fall[depth - i] = true;

        Bfs(depth + 1);
        
        rowVisited[i] = false;
        rise[depth + i] = false;
        fall[depth - i] = false;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("test.txt", "r", stdin);

    cin >> n;

    Bfs(1);

    cout << count;

    return 0;
}