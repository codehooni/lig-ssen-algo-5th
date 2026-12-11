#include <iostream>
#include <vector>

#include <iostream>
#include <vector>
#include <algorithm>


using namespace std;
// 알고리즘: 투 포인터
// 시간복잡도: O(NlogN) (N: 모든 부분합의 개수 최대 : (1000*1001)/2)
// 풀이 방법:
//  1) 각 배열의 누적값을 입력과 동시에 구한다
//  2) 모든 부분합을 저장하는 배열을 구현한다
//  3) 후속으로 투 포인터 기법을 활용하기 위해 2)에서 구한 배열을 오름차순으로 정렬한다
//  4) 투 포인터 기법으로 두 부분합의 값을 구하며 정답을 찾는다

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	// Step 1: 데이터 입력
	long long T;
	cin >> T;

	int tmp;
	int len1;
	cin >> len1;
	vector <int> sumA(len1+1, 0);
	for (int i = 1; i < len1+1; i++) {
		cin >> tmp;
		sumA[i] += sumA[i - 1] + tmp;
	}

	int len2;
	cin >> len2;
	vector<int> sumB(len2 + 1, 0);
	for (int i = 1; i < len2+1; i++) {
		cin >> tmp;
		sumB[i] += sumB[i - 1] + tmp;
	}

	// Step2: 모든 부 배열의 합 저장
	vector<int> subA;
	for (int i = 0; i < len1; i++) {
		for (int j = i + 1; j <= len1; j++) {
			subA.push_back(sumA[j] - sumA[i]);
		}
	}

	vector<int> subB;
	for (int i = 0; i < len2; i++) {
		for (int j = i + 1; j <= len2; j++) {
			subB.push_back(sumB[j] - sumB[i]);
		}
	}

	// Step 3: 오름차순으로 정렬하기 (투 포인터를 쓰기 위해서)
	sort(subA.begin(), subA.end());
	sort(subB.begin(), subB.end());

	// Step 4: 투 포인터로 구현하기 (양끝에저 좁혀오는 투 포인터 적용)
	long long answer = 0;
	int idxA = 0;
	int idxB = subB.size()-1;
	int sum = 0;
	while (idxA < subA.size() && idxB >=0 ) {
		sum = subA[idxA] + subB[idxB];
		if (sum < T) idxA++;
		else if (sum > T) idxB--;
		else{
			int a = subA[idxA];
			int b = subB[idxB];

			long long cntA = 0;
			long long cntB = 0;
			while (idxA < subA.size() && subA[idxA] == a) {
				cntA++;
				idxA++;
			}

			while (idxB  >= 0  && subB[idxB] == b) {
				cntB++;
				idxB--;
			}
			answer += cntA * cntB;

		}
	}


	cout << answer << '\n';

	return 0;


}