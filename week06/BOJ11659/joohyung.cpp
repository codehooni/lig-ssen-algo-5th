#include <iostream>
#include <vector>

using namespace std;
// 알고리즘: 구간 합
// 시간 복잡도: O(N)
// 풀이 방법: 지난 주 스터디에서 의찬님이 알려주신 구간 합 기법을 그대로 활용하였습니다. 다만 입출력을 진행하는 오버헤드가 크기 때문에 시간 초과 문제를 해결하기 위하여 AI에 도움을 받았습니다. 
// 
int main() {

	ios::sync_with_stdio(false); // C stdio와의 동기화를 끊어 C++ 스트림이 자체 버퍼를 쓰게 함
	cin.tie(nullptr);  // cin 입력 전마다 cout을 자동 flush하지 않게 함
	int N, M;
	cin >> N >> M;

	vector<long long> sum(N + 1, 0);
	long long x;

	for (int i = 1; i <= N; i++) {
		cin >> x;
		sum[i] = sum[i - 1] + x;
	}

	int start, end;
	for (int i = 0; i < M; i++) {
		cin >> start >> end;
		cout << sum[end] - sum[start - 1]<<'\n'; // endl을 사용하면 매 라인마다 flush를 적용하기 때문에 오버헤드를 유발할 수 있다
	}

	return 0;
}