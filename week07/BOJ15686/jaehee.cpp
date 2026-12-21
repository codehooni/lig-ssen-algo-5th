#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
핵심로직 : next_permutation을 이용하여 치킨집을 m개 선택하는 모든 경우를 구하고, 
            각 경우마다 집과 치킨집 사이의 거리를 계산하여 최소값을 구한다.
사용근거 : next_permutation을 이용하여 조합을 구하는 방법은 이번주
            에 배웠으므로 사용하였으며, 거리 계산은 맨해튼 거리를 이용하였다.
시간복잡도 : O(k! * n^2)
AI사용여부 : 시간이 부족하여 AI로 코드 받아서 공부하였습니다. 
            next_permutation을 이용하여 조합을 구하는 방법과 거리 계산 방법을 이해하고 적용하였습니다.

*/
int main() {
    int n, m;
    cin >> n >> m;

    vector<pair<int, int>> houses, chickens;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int x;
            cin >> x;
            if (x == 1) houses.push_back({i, j});
            else if (x == 2) chickens.push_back({i, j});
        }
    }

    int k = chickens.size();
    vector<int> pick(k, 0);
    fill(pick.end() - m, pick.end(), 1);

    int answer = INT_MAX;
    do {
        int total = 0;
        for (auto& [hr, hc] : houses) {
            int best = INT_MAX;
            for (int i = 0; i < k; i++) {
                if (!pick[i]) continue;
                int dist = abs(hr - chickens[i].first) + abs(hc - chickens[i].second);
                best = min(best, dist);
            }
            total += best;
            if (total >= answer) break;
        }
        answer = min(answer, total);
    } while (next_permutation(pick.begin(), pick.end()));

    cout << answer << '\n';
    return 0;
}