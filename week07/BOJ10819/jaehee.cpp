#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;
/*
핵심로직 : 스터디때 보았던 함수인 next_permutation을 이용하여 정렬 후 사용하여서 모든 순열을 구하고, 
            그 순열마다 합을 구하여 최대값 비교를 통해최댓값을 구한다.
사용근거 : 문제가 배열의 순서를 사용하는 문제이다보니 순열을 사용해야될거같다는 생각에 순열을 구하는 함수인
            next_permutation을 사용하였다.
시간복잡도 : P(N!*N)
AI사용여부 : next_permutation 사용법을 위해 사용하였다.
*/
int main() {
	int N;
	int A[10] = {};
	vector<int>P;
	bool used[10] = {};
	cin >> N;
	for (int i = 0; i < N; ++i) {
		cin >> A[i];
	}
	sort(A, A + N);
	
	int max = 0;
	do {
		int sum = 0;
		for (int i = 0; i < N-1; ++i) {
			if (A[i] >= A[i + 1]) sum += A[i] - A[i + 1];
			else sum += A[i + 1] - A[i];
		}
		if (max < sum) max = sum;
	} while (next_permutation(A, A + N));

	cout << max;
}