/*

0. 선택근거
- 가장 먼저 떠오른 생각 브루트포스 먼저

- 선택을 for문으로 하니까 엉망진창이 되었다.
- 이전에 이 문제를 푼 기억이 나서 그 코드를 다시 보았다. 
- combination을 사용하고 있어서 어렴풋이 기억이 나는 대로 다시 조합으로 문제를 풀었다.

1. 아이디어
- 가장 먼저 떠오른 생각 브루트포스 먼저 (실패: 하나씩 제외하면 남는 조합이 최적이라는 보장이 없음)
- for(모든 집)
    - for(모든 치킨 집)
        집부터 치킨집까지 거리를 구한다.
        집과 치킨집에 각 거리를 추가한다.

- 거리의 합이 가장 작은 치킨집을 제외한다.
- 그 치킨 집을 제외한 거리를 구한다.

edited (성공)
- 치킨집을 뽑는 모든 경우의 수를 찾는다. (조합)
- 집에서 치킨집으로 가는 최단 거리를 계산한다.

2. 시간복잡도
- O(CcM x H x M); C ≤ 13, H ≤ 100, M ≤ C
    - MAX ≤ 1,201,200 (13C7 = 1716, 1716 x 100 x 7)

3. 자료구조
- chLoc: vector<pair<int, int>>
- hoLoc: vector<pair<int, int>>

*/

#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>
#include <cstdlib>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    /*

    Input Data

    */
    int N, M; cin >> N >> M;

    vector<pair<int, int>> chLoc, hoLoc;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            int x; cin >> x;
            if(x == 1) hoLoc.push_back({i, j});
            if(x == 2) chLoc.push_back({i, j});
        }
    }
        
    /*

    Logic
    
    */
    int answer = 1e9;

    vector<int> mask(chLoc.size(), 0);
    fill(mask.begin(), mask.begin() + M, 1);
    do {
        vector<pair<int, int>> chCombi;
        for(size_t i = 0; i < chLoc.size(); i++)
            if(mask[i]) chCombi.push_back(chLoc[i]);
        
        int total = 0;
        for(auto [hI, hJ] : hoLoc) {
            int dist = 1e9;
            for(auto [cI, cJ] : chCombi)
                dist = min(dist, abs(cI - hI) + abs(cJ - hJ));
            total += dist;
        }
                
        answer = min(answer, total);
    } while(prev_permutation(mask.begin(), mask.end()));

    cout << answer;

    return 0;
}
