#include <bits/stdc++.h>
using namespace std;

// 핵심로직:
// 1. 드론의 이탈 시각을 기준으로 오름차순 정렬
// 2. 가장 먼저 이탈하는 드론의 이탈 시각에 레이저 가동
// 3. 기존 레이저로 격추할 수 없는 드론이 나타나면
//    해당 드론의 이탈 시각에 새로운 레이저 가동

// 선택근거:
// 모든 드론은 자신의 체류 구간에서 레이저와 만나야 함.
// 가장 먼저 이탈하는 드론의 이탈 시각에 가동하면
// 해당 드론을 격추하면서 이후 드론을 격추할
// 가능성을 최대화할 수 있음.
// 따라서 기존 레이저로 격추할 수 없는 경우에만
// 새롭게 가동하는 그리디 방식이 최적해를 보장함.



bool cmp(const vector<int>& a, const vector<int>& b) {
    return a[1] < b[1];
}

int solution(vector<vector<int>> drones, int d) {
    int answer = 0;

    // 기존 레이저가 꺼지는 시각
    long long laser_end = -1;

    // 드론의 이탈 시각 기준 오름차순 정렬
    sort(drones.begin(), drones.end(), cmp);

    for (const auto& drone : drones) {
        long long s = drone[0];
        long long e = drone[1];

        // 기존 레이저가 꺼진 이후에 드론이 진입한다면
        // 기존 레이저로 격추할 수 없음
        if (s > laser_end) {

            // 드론의 이탈 시각에 레이저 가동
            laser_end = e + d;
            answer++;
        }
    }

    return answer;
}