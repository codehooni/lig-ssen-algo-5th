/*

0. 선택근거
- 최소 이기 때문에 BFS 사용

1. 아이디어
- BFS를 사용하여 최소 명령 횟수를 구한다.

2. 시간복잡도
- V ⩽ 10,000
- E ⩽ 40,000
- O(V + E) ⩽ 50,000

3. 자료구조
- q: queue<int, string> // num, commands
- num: int
- commands: string

*/
#define MAX_N 10000

#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <algorithm> // pair

using namespace std;

int getNum(int num, char c) {
    switch(c) {
        case 'D': return (num * 2) % MAX_N;
        case 'S': return num == 0 ? 9999 : num - 1;
        case 'L': return ((num % 1000) * 10) + (num / 1000);
        case 'R': return (num / 10) + ((num % 10) * 1000);
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int K;
    cin >> K;

    for(int i = 0; i < K; i++) {

        int s, e;
        cin >> s >> e;

        queue<pair<int, string>> q;
        vector<bool> visited(MAX_N, false);

        q.push({s, ""});
        visited[s] = true;

        while(!q.empty()) {
            auto [num, comm] = q.front(); q.pop();

            if(num == e) {
                cout << comm << endl;
                break;
            }

            for(char c: {'D', 'S', 'L', 'R'}) {
                int next = getNum(num, c);
                if(visited[next]) continue;

                q.push({next, comm + c});
                visited[next] = true;
            }
        }

    }

    return 0;
}
