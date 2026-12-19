#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

/*
    시간 복잡도: O(N * M * K_C_M) (M <= K <= 13)
    접근 방식 및 선택 근거:
        1. 치킨집의 최대 수가 13이므로 경우의 수가 커지는 구간(대략 7개 선택)도 범위가 충분히 작음
        2. 집의 개수가 최대 2N개로 100개이므로 각 집과 모든 치킨집을 비교해도 된다고 생각함(100 * 13)
        3. 1,2를 바탕으로 완전탐색으로 가능한 치킨집 목록을 구한 후 도시의 최소 치킨거리를 구하면 되겠다고 판단함
    핵심 로직:
        1. 각 좌표와 치킨 거리를 구하기 위한 연산자 오버로딩을 포함해 구조체 정의
        2. 집의 위치와 치킨집 위치를 모두 수집
        3. 완전탐색으로 남길 치킨집을 구하고 도시의 치킨거리를 계산하며 최솟값 갱신
*/

#define MAX_DIST 10001

struct Coordinates {
	int y, x;
	int operator+(const Coordinates& other) const {
		return abs(y - other.y) + abs(x - other.x);
	}
};

int N, M;
vector<Coordinates> homes, chickens;

int getDist(vector<int>& selected) {
	int total = 0;

	for (Coordinates h : homes) {
		int dist = MAX_DIST;
		for (int i : selected) {
			dist = min(dist, h + chickens[i]);
		}
		total += dist;
	}

	return total;
}

int combination(int start, int n, int k) {
    static int minDist = MAX_DIST;
	static vector<int> selected;

	if (k == 0) {
		minDist = min(minDist, getDist(selected));
		return minDist;
	}

	for (int i = start; i < n; i++) {
		selected.push_back(i);
		combination(i + 1, n, k - 1);
		selected.pop_back();
	}

    return minDist;
}

void input_data() {
	int v;

	cin >> N >> M;
	
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			cin >> v;
			if (v == 1) homes.push_back({ i, j });
			else if (v == 2) chickens.push_back({ i, j });
		}
	}
}

int main(void) {
	input_data();
	cout << combination(0, chickens.size(), M) << endl;
	return 0;
}