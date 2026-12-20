#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

/*
 1. 핵심 로직 : 집과 치킨집 좌표의 목록을 작성하고, DFS(백트래킹)으로 남길 치킨집 M개의 조합을 모두 탐색하여
               도시의 치킨 거리 최솟값을 구한다.
               제거하는 순서는 결과에 영향을 주지 않으므로 조합으로 접근했고,
               치킨집 개수(K <= 13)가 충분히 작아 모든 조합을 확인하는 DFS 백트래킹으로 풀었다.
 2. 선택 근거 : 처음에는 치킨집을 하나씩 제거하는 greedy를 시도하였으나 최적을 보장하지 못하여 백트래킹으로 전환
               시간복잡도: O( C (K,M) * H * K) (k=치킨집, H=집)
               
*/

int N, M;
vector<pair<int, int>> house, chicken;
vector<int> chosen;
int answer = 1e9;

// 치킨집의 거리를 합을 구하는 함수
int calcCityDist() {
    int total = 0;
    for (const auto& h : house) {
        int best = 1e9;
        for (int idx : chosen) {
            int d = abs(h.first - chicken[idx].first) + abs(h.second - chicken[idx].second);
            best = min(best, d);
        }
        total += best;
    }
    return total;
}

void dfs(int start) {
    // M개의 치킨집을 고른 뒤 answer 갱신
    if (static_cast<int>(chosen.size()) == M) {
        answer = min(answer, calcCityDist());
        return;
    }
    // 각 치킨집을 chosen 큐에 넣으면서 비교
    for (int i = start; i < static_cast<int>(chicken.size()); i++) {
        chosen.push_back(i);
        dfs(i + 1);
        chosen.pop_back();
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int v;
            cin >> v;
            if (v == 1) house.push_back({ i, j });
            else if (v == 2) chicken.push_back({ i, j });
        }
    }

    dfs(0);
    cout << answer << '\n';
    return 0;
}
