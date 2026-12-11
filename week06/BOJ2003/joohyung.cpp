#include <iostream>
#include <vector>
// 알고리즘: 투 포인터, 
// 시간 복잡도: O(N)
// 풀이 방법: 1) 입력 정보를 받는다 2) 누적합이 작으면 구간을 늘리고 누적합이 크며 구간을 줄이면서 경우의 수를 구한다

using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int N;
	long long M;
	cin >> N >> M;
	vector <int> arr(N + 1, 0);

	for (int i = 0; i < N; i++) {
		cin >> arr[i];
	}

	int answer = 0;
	int front = 0, rear = 0;
	long long sum = arr[0];
	while (rear<N) {
		if (sum <= M) { // Case 1: 누적합이 더 작은 경우
            if (sum==M) answer++;
			sum+=arr[++rear];
            
		}
		else { // Case 2: 누적합이 더 큰 경우
			sum -= arr[front++];
            if (front>rear){ // Case 2-1: 원소 하나가 M보다 커서 구간이 비어버린 경우 (front > rear)
			//           → rear를 front 위치로 옮겨 원소 하나짜리 구간으로 다시 시작
                sum+=arr[++rear];
            }
		}
	}
	cout << answer << endl;
	return 0;
	
}