#include <iostream>
#include <deque>
#include <tuple>
#include <algorithm>

using namespace std;

/*
    시간 복잡도: O(N)
    접근 방식: BFS로 각 숫자마다 DSLR 명령을 수행하고 카운팅하며 변환 숫자의 최소 카운트를 찾으면 된다고 생각
    선택 근거:
        1. 연산 수행마다 횟수가 1씩 일정하게 증가하므로 BFS로 탐색하면 되겠다고 판단
        2. 문자열 누적으로 인한 메모리 사용량을 줄이기 위해, 이전 연산을 역추적할 수 있도록 기록
    핵심 로직:
        1. 현재값에서 값을 변환하기 위해 수행한 연산과 이전값를 기록하며 BFS 진행
        2. 목표값에 도달한 경우 수행 연산들을 역추적하며 수행한 명령어를 생성해 반환
*/

#define MAX_LIMIT 10000

// 명령 역추적을 위해 변환 이전 인덱스와 변환 시 사용한 명령을 저장
struct Calc {
    int prev = MAX_LIMIT;
    char code;
};

int D(int n) {
    return (2 * n) % MAX_LIMIT;
}

int S(int n) {
    return n != 0 ? n - 1 : 9999;
}

int L(int n) {
    int n10 = n * 10;
    return n10 % MAX_LIMIT + n10 / MAX_LIMIT;
}

int R(int n) {
    return n / 10 + (n % 10) * 1000;
}

pair<char, int (*)(int)> dslr[] = { { 'D', D },{ 'S', S },{ 'L', L },{ 'R', R } };

// 이전 명령을 역추적하며 변환 명령어 생성
string getCommands(int last, Calc *visited) {
    int idx = last;
    string res = "";

    while (visited[idx].prev != -1) {
        res += visited[idx].code;
        idx = visited[idx].prev;
    }

    reverse(res.begin(), res.end()); // 역추적했기 때문에 역순으로 변환
    return res;
}

string bfs(int a, int b) {
    if (a == b) return "";

    Calc visited[MAX_LIMIT];
    deque<int> q = { a };
    visited[a].prev = -1;

    while (!q.empty()) {
        int cur = q.front();
        q.pop_front();

        for (auto op : dslr) {
            char name = op.first;
            int next = op.second(cur);

            if (visited[next].prev != MAX_LIMIT) continue;
            visited[next].prev = cur;
            visited[next].code = name;
            if (next == b) return getCommands(next, visited);
            q.push_back(next);
        }
    }

    return "";
}

int main() {
    int T, A, B;

    cin >> T;
    for (int i = 0; i < T; i++) {
        cin >> A >> B;
        cout << bfs(A, B) << endl;
    }

    return 0;
}