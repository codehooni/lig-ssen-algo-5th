#include <iostream>
#include <string>
#include <queue>
using namespace std;

/*
초기에는 R과 L을 구하는데 있어 정수형을 문자열로 변경후에 움직이고 다시 정수형으로 변환하여 반환했다.
하지만 시간초과가 났다. 아무리 생각해도 원인이 이해가안가 ai에게 도움을 요청했다. 음 역시 ai
아주 똑똑한놈이다. 문자열 시간복잡도 O(n) 이라서 문자열을 계속해서 붙이는 과정에서 시간초과가 발생한것이다.
백준이 시간 초과에대해 좀 까다로운 것인가.. 싶기도하고 다음부턴 조심해야겠다.
해당 문제는 최단 경로이기 때문에 bfs를 사용했다.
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
