#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

/*
    시간 복잡도: O(N)
    접근 방식 및 선택 근거:
        고정된 K일 동안 온도합을 구해야 하고, N과 K의 최대 범위가 10만이므로 슬라이딩 윈도우를 써야겠다고 생각함
    핵심 로직:
        1. 주어진 온도값을 순차적으로 누적하며, K일이 넘었을 때 이전 온도값을 앞에서부터 1개씩 차감
        2. K일마다 온도합의 최대값을 갱신
*/

#define MIN_VAL -10000001

int main(void) {
	int N, K, num;
	int answer = MIN_VAL, curr = 0;
	vector<int> nums;

	cin >> N >> K;
	for (int i = 0; i < N; i++) {
		cin >> num;
		curr += num;
		if (i >= K) curr -= nums[i - K];
		if (i >= K - 1) answer = max(answer, curr);
		nums.push_back(num);
	}

	cout << answer << endl;

	return 0;
}