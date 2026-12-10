#include <iostream>
#include <vector>
#include <climits>

using namespace std;
// 알고리즘: 누적합(Prefix Sum)
// 시간 복잡도: O(N)
// 풀이:
//   1) 입력을 받으면서 누적합 배열 sum을 만든다.
//   2) 길이 K인 모든 구간 [i+1, i+K]의 합을 sum[i+K] - sum[i]로 O(1)에 구한다.
//   3) 그중 최댓값을 출력한다.
int main() {
	ios::sync_with_stdio(false); // C stdio와의 동기화를 끊어 입출력 속도 향상
	cin.tie(nullptr);    // cin 입력 전 cout 자동 flush 해제

	int N, K;
	cin >> N >> K;

    // sum[i]: 1번째부터 i번째 원소까지의 합 (sum[0] = 0)
	vector<int> sum(N + 1, 0); // sum[idx]: idx까지의 누적값
	int tmp;
	
	for (int i = 1; i <= N; i++) {
		cin >> tmp;
		sum[i] = sum[i - 1] + tmp;
	}

	int max = INT_MIN; // 구간합이 음수일 수 있으므로 최솟값으로 초기화

    // i: 구간 시작 직전 인덱스 (구간은 i+1 ~ i+K)
	for (int i = 0; i <= N - K; i++) {
		int delta = sum[i + K] - sum[i]; // 길이 K인 구간의 합
		if (delta > max) max = delta;
	}

	cout << max << '\n';
	return 0;
}