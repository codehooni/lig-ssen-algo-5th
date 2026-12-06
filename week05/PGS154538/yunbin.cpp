#include <string>
#include <vector>
#include <algorithm>
using namespace std;

/*

핵심 로직
y에서 시작해서 3으로 나눌 수 있으면 나누고, 2로 나눌 수 있으면 그것도 해본다.
n을 빼도 x 이상이면 빼는 경우도 이어서 본다. x에 도착하면 지금까지 찾은 최소 횟수를 갱신한다.
이미 최소 횟수만큼 연산했거나 x보다 작아지면 그만 본다. 같은 숫자에 전에 왔을 때보다
더 적은 횟수로 도착했을 때만 다시 탐색한다. 끝까지 x를 못 찾으면 -1을 반환한다.

선택 근거
이 문제를 리뷰하는 분에게 죄송합니다.
사실 bfs로 최적의 해를 구할 수 있는 문제이지만 자존심? 해보고 싶다 dfs로 가능할 거 같다
이 생각이 들어서 억지로 쥐어짰습니다.

dfs에서는 y값에서부터 시작했다. x부터 시작하면 2나 3을 곱하는 걸 일단 다 생각해야 하는데,
마지막에서 시작하면 해당 숫자를 3이나 2로 나눌 수 있는가? 하고 먼저 볼 수 있다.
나눌 수 있으면 그쪽으로 dfs를 진행해보고, n을 더했던 연산은 거꾸로 n을 빼서 가보기로 했다.
이렇게 하면 나누어떨어지는 경우만 나눗셈을 해보니까 쓸데없이 곱해보는 경우를 줄일 수 있겠다 싶었다.
나눌 수 있는 숫자여도 n을 먼저 빼는 쪽이 더 짧을 수 있어서 빼는 경우도 같이 봤다.

그리고 dfs에서 백트랙킹을 사용했다. 나눗셈부터 타고 들어가다가 운 좋게 x에 빨리 도착하면,
그때 찾은 횟수를 두고 다른 경로가 그 횟수까지 갔을 때 일찍 끊을 수 있겠다 싶었다.
또 같은 숫자라도 전에 갔을 때보다 연산을 적게 하고 왔으면 뒤의 연산을 똑같이 해도 더 짧게 끝난다.
그래서 방문 여부만 두는 대신 그 숫자까지 몇 번 만에 왔는지를 적어뒀다.
다음에는 bfs로 풀어보겠습니다.

AI 활용
글 정리에 도움을 받았다.

*/

int Min = 10000000;
int target;
int num;
int visited[1000001];
void dfs(int number, int cnt)
{
    if (cnt >= Min || number < target)
        return;
    if (visited[number] <= cnt)
        return;

    if (number == target)
    {
        Min = cnt;
        return;
    }

    visited[number] = cnt;

    if (number % 3 == 0)
        dfs(number / 3, cnt + 1);
    if (number % 2 == 0)
        dfs(number / 2, cnt + 1);
    if (number - num >= target)
        dfs(number - num, cnt + 1);
}

int solution(int x, int y, int n)
{
    int answer = 0;
    target = x;
    num = n;
    fill(visited, visited + 1000001, 10000000);
    dfs(y, 0);

    return Min == 10000000 ? -1 : Min;
}