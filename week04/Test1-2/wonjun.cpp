#include <vector>
#include <algorithm>

using namespace std;

/*
1. 핵심 로직: t 위치의 각 레이저는 (t,t+d) 구간을 차지하므로, 각 드론 (s,e)에 대해서
t <= e, t + d >=s일때 겹친다. 따라서 s-d <= t <= e
2. 논리 근거: 기존의 자동차 진입/진출 문제에서 t가 점이 아닌 구간으로 바뀐 점을 응용한다
시간복잡도: 정렬 O(n * log n) + 순회 O(N)
*/

int solution(vector<vector<int>> drones, int d) {
    vector<pair<long long, long long>> iv;  // drones(s,e) = iv(s-d, e)
    iv.reserve(drones.size());
    for (auto& dr : drones) {
        long long lo = (long long)dr[0] - d;
        long long hi = dr[1];
        iv.push_back({hi, lo});
    }
    sort(iv.begin(), iv.end());  // 기본 정렬 = hi 기준 정렬

    int count = 0;
    long long last = LLONG_MIN;  // 마지막 가동 시각
  
    for (auto& [hi, lo] : iv) {
        //if (count > 0 && lo <= last) continue;
        if (lo <= last) continue;
        
        last = hi;     // 새로 설치 시 last 갱신
        count++;
    }
    return count;
}
