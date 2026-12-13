#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// 알고리즘: 단순 구현
// 시간 복잡도: O(4*8*K)
// 풀이 방법: 각 톱니바퀴의 회전여부와 방향을 저장하는 별도의 배열 활용
int arr[5][8]; // 톱니바퀴들을 저장하는 배열
vector <bool> check(5, false); // 각 톱니바퀴가 회전하는지 확인
vector <int> dirs(5, 0); // 각 톱니 바퀴의 방향 확인


void update(const int& target, const int& dir) {
	// 표적 톱니바퀴 왼쪽이 회전 가능한지 여부 확인
	for (int i = target; i > 1; i--) {
		if (arr[i][6] != arr[i - 1][2] && check[i]) {
			check[i - 1] = true;
			dirs[i - 1] = dirs[i] * -1;
		}
	}

	// 표적 오른쪽 톱니바퀴들이 회전 가능 여부 확인
	for (int i = target; i < 4; i++) {
		if (arr[i][2] != arr[i + 1][6] && check[i]) {
			check[i + 1] = true;
			dirs[i + 1] = dirs[i] * -1;
		}
	}

	for (int i = 1; i <= 4; i++) { // 회전을 진행
		if (check[i]) {
			int tmp;
			if (dirs[i] == 1) { // 시계 방향 (가장 오른쪽에 값을 미리 저장하고 앞에서 끌어오는 방식)
				tmp = arr[i][7];
				for (int j = 7; j >0; j--) // 배열을 왼쪽으로 이동
				{
					arr[i][j] = arr[i][j - 1];
				}
				arr[i][0] = tmp;
			}
			else if (dirs[i] == -1) { // 반시계 방향 (가장 앞의 값을 저장하고 뒤에서 당기는 방식)
				tmp = arr[i][0];
				for (int j = 0; j < 7; j++) {
					arr[i][j] = arr[i][j + 1];
				}
				arr[i][7] = tmp;

			}
		}
	}

	for (int i = 0; i < 5; i++) {
		check[i] = false;
		dirs[i] = 0;
	}
}
int main() {
	string tmp;
	for (int i = 1; i <= 4; i++) {
		cin >> tmp;
		for (int j = 0; j < tmp.size(); j++) {
			arr[i][j] = tmp[j] - '0';
		}
	}

	int K;
	cin >> K;

	int target, dir;
	for (int i = 0; i < K; i++) {
		cin >> target >> dir;
		check[target] = true;
		dirs[target] = dir;
		update(target, dir);
	}

	int answer = 0;
	for (int i = 1; i <= 4; i++) {
		if (arr[i][0]) {
			answer += pow(2, i - 1);
		}
	}

	cout << answer << endl;
	return 0;
}