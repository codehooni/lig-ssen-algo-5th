#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <climits>
#define MAX_N (50)

using namespace std;

// 백준 15686 치킨 배달
// 알고리즘: 조합 (백트래킹)
// 아이디어: 치킨집이 최대 13개라 그중 M개를 고르는 경우의 수가 최대 C(13, 6) = 1,716개다.
//           따라서 모든 조합을 전부 확인해도 시간이 충분하다.
// 시간 복잡도: O(C(K, M) · H · M)
//             K = 전체 치킨집 수(≤ 13), H = 집의 수
//             (조합 C(K, M)개 × 조합마다 집 H개에서 선택된 치킨집 M개까지 거리 계산)
// 풀이:
// 1) 입력을 받으면서 집과 치킨집의 좌표를 각각 리스트에 저장한다.
// 2) DFS(백트래킹)로 전체 치킨집 중 M개를 고른다.
// 3) M개를 다 고르면 도시의 치킨 거리를 계산하고 최솟값을 갱신한다. (O(H · M))

struct Point {
	int r, c;
};

int N, M;
int city[MAX_N][MAX_N];        // 도시 지도 (0: 빈 칸, 1: 집, 2: 치킨집)
vector<Point> houses;          // 모든 집의 좌표
vector<Point> chickens;        // 모든 치킨집의 좌표
vector<Point> selected;        // 현재 조합에서 고른(남길) 치킨집의 좌표

int minCityDist = INT_MAX;     // 지금까지 찾은 도시의 치킨 거리 최솟값

void input_data() {
	cin >> N >> M;

	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++)
		{
			int cell;
			cin >> cell;
			if (cell == 1) {
				houses.push_back({ i,j });
			}
			else if (cell == 2) {
				chickens.push_back({ i,j });
			}
			city[i][j] = cell;
		}
	}
}

// 선택된 치킨집 기준으로 도시의 치킨 거리(각 집의 치킨 거리 합)를 구하고 최솟값을 갱신한다.
void calcCityDist() {
	int cityDist = 0;

	for (int i = 0; i < houses.size(); i++) {
		Point house = houses[i];
		int nearest = INT_MAX;  // 이 집의 치킨 거리 (가장 가까운 치킨집까지의 거리)
		for (int j = 0; j < selected.size(); j++) {
			int dist = abs(house.r - selected[j].r) + abs(house.c - selected[j].c);
			if (dist < nearest) nearest = dist;
		}
		cityDist += nearest;
	}

	if (cityDist < minCityDist) {
		minCityDist = cityDist;
	}
}

// start: 이번에 고를 수 있는 첫 치킨집 인덱스 (중복 조합 방지)
void selectChickens(int start) {
	if (selected.size() == M) { // 종료 조건: M개를 모두 고름
		calcCityDist();
		return;
	}

	for (int i = start; i < chickens.size(); i++) {
		selected.push_back(chickens[i]);   // 선택
		selectChickens(i + 1);             // 다음 치킨집 탐색
		selected.pop_back();               // 원상복구 (백트래킹)
	}
}

int main() {
	// freopen("백준15686.txt", "r", stdin);

	// 1) 입력: 집과 치킨집 좌표 저장
	input_data();

	// 2) 치킨집 M개를 조합으로 고르고, 조합마다 도시의 치킨 거리 계산
	selectChickens(0);

	// 3) 정답 출력
	cout << minCityDist << '\n';
	return 0;
}