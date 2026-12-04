/*

0. 선택근거
- 그리디 문제가 보자마자 떠올랐다. 이전에 풀었던 문제에서 끝 점에 대해 d를 추가해주는 방식이 바로 떠올랐다.

1. 아이디어
- 드론의 끝시간을 기준으로 오름차순 정렬
- 드론의 끝시간을 처음 레이저를 키는 시간으로 정한다.
- 다음 드론의 첫 시간이 레이저를 키는 시간 + d보다 작거나 같다면 다음 드론으로 넘어간다.
- 그렇지 않다면, 다음 드론의 끝시간을 다시 레이저를 키는 시간으로 정한다.
- 위 과정을 드론을 모두 탐색할 때까지 반복한다.

2. 시간복잡도
- O(NlogN): N ⩽ 100,000

3. 자료구조
- last time: long long (e + d ⩽ 4,000,000,000: int의 범위를 넘는다.)
- answer: int
*/

#include <vector>
#include <algorithm>

using namespace std;

bool cmp(const vector<int>& a, const vector<int>& b) {return a[1] < b[1];}

int solution(vector<vector<int>> drones, int d) {
    sort(drones.begin(), drones.end(), cmp);

    long long lastTime = -1 - d;
    int answer = 0;

    for(auto& drone : drones) {
        if(lastTime + d < drone[0]) {
            lastTime = drone[1];
            answer++;
        }
    }

    return answer;
}
