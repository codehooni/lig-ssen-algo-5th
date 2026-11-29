#include <string>
#include <vector>
#include <algorithm>

using namespace std;
//1. 핵심 로직: 드론을 사거리를 벗어나는 시각(e)이 빠른 순서로 정렬하고 앞에서부터 하나씩 본다.
//              드론이 들어오는 시각(s)이 마지막 레이저가 꺼지는 시각보다 뒤면 그 레이저로 못 맞히므로,
//              이 드론이 나가는 시각 e에 새로 가동한다. 그러면 레이저는 [e, e + d] 동안 켜져 있다.
//              s가 레이저가 꺼지는 시각보다 앞이거나 같으면 이미 맞으므로 아무것도 안 한다.
//2. 선택 근거: 단속카메라 문제와 같은 그리디다. 가장 먼저 사거리를 벗어나는 드론부터 챙겨야 하고,
//              그 드론을 맞힐 수 있는 가장 늦은 시각 e에 가동해야 뒤에 오는 드론까지 최대한 같이 맞힌다.
//              e 순서로 정렬했으므로 뒤 드론은 e가 같거나 커서 레이저가 켜지는 시각 이후까지 남아 있다.
//              그래서 레이저가 꺼지는 시각과 s만 비교하면 된다.
//              시각과 d가 최대 20억이라 e + d가 int 범위(약 21억)를 넘을 수 있어서 long long을 썼다.
//              드론이 최대 100,000대라 정렬 후 한 번 훑는 방식으로 충분하다.
//3. 시간 복잡도: O(N log N) (정렬 N log N + 한 번 훑기 N)

bool cmp(const vector<int>& a, const vector<int>& b) {
	return a[1] < b[1];                   // 드론이 사거리를 벗어나는 시각(e)이 빠른 순서
}

int solution(vector<vector<int>> drones, int d) {
	sort(drones.begin(), drones.end(), cmp);

	int answer = 0;
	long long laserEnd = -1;              // 마지막 레이저가 꺼지는 시각 (아직 가동 안 함)

	for (int i = 0; i < (int)drones.size(); i++) {
		long long s = drones[i][0];
		long long e = drones[i][1];
		if (s > laserEnd) {               // 마지막 레이저가 꺼진 뒤에 들어오는 드론
			laserEnd = e + d;             // 이 드론이 나가는 시각 e에 가동 → [e, e + d]
			answer++;
		}
	}
	return answer;
}
