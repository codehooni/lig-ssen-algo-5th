#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector> 
#include <cmath>
#include <cstdio>
#include <algorithm>
using namespace std;
// 알고리즘: 순열
// 시간 복잡도: O(N!*N)
// 아이디어: N ≤ 8이므로 가능한 순열이 최대 8! = 40,320개라 전부 확인해도 충분하다.
// 풀이: 백준 1759처럼 DFS + 백트래킹 구조를 쓴다.
//       단, 조합은 "다음 인덱스부터" 고르면 중복이 생기지 않지만,
//       순열은 매번 0번부터 다시 보므로 visited 배열로 이미 쓴 원소를 거른다.
// 시간 복잡도: O(N! · N)  (순열 N!개 × 순열마다 합 계산 O(N))

int N;
vector<int> arr; // 입력 배열
vector<int> permutations;  // 현재 만드는 순열: permutations[k] = k번째 자리에 놓인 원소의 arr 인덱스

vector<bool> visited;// 지금까지 찾은 식의 최댓값
int Largest = 0;
void input_data() {
	cin >> N;
	for (int i = 0; i < N; i++)
	{
		int tmp;
		cin >> tmp;
		arr.push_back(tmp);
	}
}

// 완성된 순열에 대해 |A[0]-A[1]| + |A[1]-A[2]| + ... + |A[N-2]-A[N-1]|을 계산하고 최댓값 갱신
void Calculate() {
	int sum = 0;
	for (int i = 1; i < N; i++) {
		sum += abs(arr[permutations[i]] - arr[permutations[i - 1]]);
	}
	if (sum > Largest) {
		Largest = sum;
	}

}
void Permutation() {
	if (permutations.size() == N) { // 종료 조건: N개를 모두 배치해 순열 하나가 완성됨
		Calculate();
		return;
	}
	for (int i = 0; i < N; i++) { // 백트랙킹 기반 DFS
		if (!visited[i]) {
			visited[i] = true;
			permutations.push_back(i);
			Permutation(); // 다음 자리 탐색
			visited[i] = false; // 원상복구 (백트래킹)
			permutations.pop_back();
		}
	}
}
int main() {
	// freopen("백준10819.txt", "r", stdin);
	input_data();
	visited.resize(N, false); // visited 배열 초기화
	Permutation();

	cout << Largest << '\n';
	return 0;
}


// 알고리즘: 순열방식
// 시간복잡도: O(n!*n) (n!: 모든 순열 경우의 수, n: next_permutation 구현을 위한 시간 복잡도)
// 풀이방식: next_permutation 함수를 활용하여 배열의 모든 순열의 경우를 활용하여 풀었습니다
#if 0
int main() {
	input_data();
	sort(arr.begin(), arr.end());
	do {
		int sum = 0;
		int prev = arr[0];
		for (int i = 1; i < N; i++) {
			sum += abs(arr[i] - prev);
			prev = arr[i];
		}
		if (sum > Largest) Largest = sum;
	} while (next_permutation(arr.begin(), arr.end()));
	cout << Largest << endl;
}
#endif