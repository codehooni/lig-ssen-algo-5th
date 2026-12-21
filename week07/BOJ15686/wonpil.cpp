#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <climits>

using namespace std;

int N, M;
int result = INT_MAX;

struct Pos {
    int x, y;
};

vector<Pos> house;
vector<Pos> chicken;
vector<int> selected;

/*
2 <= N <= 50
1 <= M <= 13

N : 도시의 크기 (N x N)
M : 남겨둘 치킨집의 최대 개수

0 : 빈 칸
1 : 집
2 : 치킨집

핵심 로직: 조합 + DFS(백트래킹) + 완전탐색

H : 집의 개수 (최대 2N)
C : 치킨집의 개수 (최대 13)
*/

void input_data() {
    cin >> N >> M;

    int value;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> value;

            if (value == 1) {
                house.push_back({i, j});
            }
            else if (value == 2) {
                chicken.push_back({i, j});
            }
        }
    }
}

void calculate_distance() {
    int total = 0;

    for (int i = 0; i < house.size(); i++) {
        int min_dist = INT_MAX;

        for (int j = 0; j < selected.size(); j++) {
            int idx = selected[j];

            int dist = abs(house[i].x - chicken[idx].x) + abs(house[i].y - chicken[idx].y);

            min_dist = min(min_dist, dist);
        }

        total += min_dist;
    }

    result = min(result, total);
}

void process(int depth, int start) {
    if (depth == M) {
        calculate_distance();
        return;
    }

    for (int i = start; i < chicken.size(); i++) {
        selected.push_back(i);

        process(depth + 1, i + 1);

        selected.pop_back();
    }
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    input_data();

    process(0, 0);

    cout << result << '\n';

    return 0;
}