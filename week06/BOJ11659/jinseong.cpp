#include <iostream>
#include <vector>

using namespace std;

/*
    시간 복잡도: O(N + M)
    접근 방식 및 선택 근거:
        1. 수열의 최대 범위나 최대 반복 횟수를 고려할 때 2중 for문은 시간 초과가 예상됨
        2. 연속적인 수의 합을 반복적으로 구해야하므로 부분합을 사용해야겠다고 생각함
    핵심 로직:
        1. 수열의 값을 입력받아 부분합 배열을 생성
        2. 주어진 입력 구간마다 부분합을 출력하며 반복
*/

int main(void) {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	
	int N, M, num, s, e;
	vector<int> pSum = { 0 };

	cin >> N >> M;
	for (int i = 0; i < N; i++) {
		cin >> num;
		pSum.push_back(pSum.back() + num);
	}

	for (int i = 0; i < M; i++) {
		cin >> s >> e;
        // endl로 하면 출력 버퍼를 지우는 동작을 포함되어 성능 저하 발생
		cout << pSum[e] - pSum[s - 1] << '\n';
	}

	return 0;
}