#include <iostream>
#include <string>
#include <queue>
using namespace std;

/*

핵심 로직
현재 숫자랑 지금까지 쓴 명령을 큐에 넣고 가능한 명령을 하나씩 적용해 본다.
새 숫자를 큐에 넣을 때 방문 처리하고, 목표 숫자를 처음 꺼냈을 때 그동안 쓴 명령을 반환한다.

선택 근거
초기에는 R과 L을 구하는데 있어 정수형을 문자열로 변경한 후에 움직이고 다시 정수형으로 변환하여 반환했다.
자리만 움직이는 거라 문자열로 바꾸면 눈에 보이는 그대로 옮길 수 있겠다 싶었다. 하지만 시간초과가 났다.
아무리 생각해도 원인이 이해가 안 가서 ai에게 도움을 요청했다. 음 역시 ai 아주 똑똑한 놈이다.
한 번만 자리를 옮기는 걸 생각했는데 bfs를 돌리는 동안 새 숫자마다 이걸 다시 하고 있었다.
정수를 문자열로 바꾸고, 옮긴 문자를 붙이고, 또 정수로 바꾸는 게 계속 반복되니까 그 부분을 정수 연산으로 바꿨다.
백준이 시간 초과에 대해 좀 까다로운 것인가.. 싶기도 하고 다음부턴 조심해야겠다.

해당 문제는 최단 경로이기 때문에 bfs를 사용했다. 명령을 하나 쓰는 게 숫자에서 숫자로 한 번 이동하는 거라
명령을 적게 쓴 경우부터 보면 된다. 같은 숫자에 도착한 다음에 할 수 있는 명령은 똑같으니까,
처음 그 숫자를 큐에 넣었을 때의 명령만 가지고 가면 되겠다고 생각했다. 답으로 명령 순서를 줘야 해서 그 순서도 같이 들고 갔다.

AI 활용
문자열로 바꿔서 자리를 옮기던 풀이의 시간초과 원인을 같이 봤다. 글 정리에도 도움을 받았다.

*/

pair<int, char> func1(int n)
{
    return {(n * 2) % 10000, 'D'};
}

pair<int, char> func2(int n)
{
    return {n == 0 ? 9999 : n - 1, 'S'};
}

pair<int, char> func3(int n)
{
    return {(n % 1000) * 10 + n / 1000, 'L'};
}

pair<int, char> func4(int n)
{
    return {(n % 10) * 1000 + n / 10, 'R'};
}

string bfs(int x, int y)
{
    pair<int, char> (*func[4])(int) = {
        func1, func2, func3, func4};

    bool visited[10000] = {false};
    queue<pair<int, string>> que;

    visited[x] = true;
    que.push({x, ""});

    while (!que.empty())
    {
        auto [number, str] = que.front();
        que.pop();

        if (number == y)
            return str;

        for (int i = 0; i < 4; i++)
        {
            auto [nextInt, nextChar] = func[i](number);

            if (visited[nextInt])
                continue;

            visited[nextInt] = true;
            que.push({nextInt, str + nextChar});
        }
    }

    return "";
}

int main(void)
{
    int n;
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        int x, y;
        cin >> x >> y;
        cout << bfs(x, y) << endl;
    }

    return 0;
}
