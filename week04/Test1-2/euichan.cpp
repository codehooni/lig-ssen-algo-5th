#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

/*
1. 핵심 로직: 정렬 후 그리디 알고리즘으로 레이저 범위를 조정해나갔다.

2. 선택 근거: 이전에 풀었던 단속 카메라 문제와 유사성을 파악해 그리디로 접근했다.

3. 틀린 이유: 값 범위를 갱신하는 로직에서 min_val, max_val를 잘못 갱신했고, 출력을 지우지 않고, 예외 처리를 안 했더니 시간 초과로 점수가 낮았다.
*/

/*
1. 적 드론 n대가 방어 구역을 통과
2. i번 드론이 시각 s부터 e까지 레이저 포대의 사거리 안에 머문다.
3. 한 번 가동하면 정확히 d만큼 유지됨.
4. 시각 t에 가동하면 t+d까지 (양 끝 포함)
5. 일순간이라도 있으면 모두 격추
6. t는 정수
7. 가동 구간이 서로 겹쳐도 됨.. 미친 문제

레이저 포대 가동 최소 횟수

1) 일단 내림차순 정렬한다.
2) 하나씩 꺼내면서 범위를 체크한다. 근데 이제 d를 고려해야 한다.
3) 기존에 고속도로처럼 최대한 끝에 맞춰서 조져보고 안 되면 쩔수

*/

int solution(vector<vector<int>> drones, int d) {
    // Step 1: 드론이 나타나는 시간(시작 시각)을 기준으로 오름차순 정렬
    sort(drones.begin(), drones.end());

    int answer = 0;
    long long min_end = drones[0][1];   // 현재 그룹의 가장 이른 끝 시각

    // Step 2: 한 번만 순회하면서 그룹 판단
    for (int i = 1; i < drones.size(); i++)
    {
        long long start = drones[i][0];
        long long end   = drones[i][1];

        if (start > min_end + d)
        {      // 현재 가동 범위로는 못 잡음 → 새로 가동
            answer++;
            min_end = end;
        }
        else
        {                        // 같은 그룹 → 가동 시점을 더 앞으로 당김
            min_end = min(min_end, end);
        }
    }

    ++answer;                           // 마지막 그룹
    return answer;
}