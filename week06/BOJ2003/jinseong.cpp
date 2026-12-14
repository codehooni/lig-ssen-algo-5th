#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int N, M;
vector<int> pSum = { 0 };

// 1. 이분탐색 활용
/*
    시간 복잡도: O(NlogN)
    접근 방식 및 선택 근거:
        1. 수열에서 연속된 숫자의 합을 반복적으로 구해야하므로 부분합을 적용하면 되겠다고 생각함
        2. 모든 부분합을 확인하는 경우에도 단순 2중 for문으로는 시간초과가 발생할 가능성이 예상됨
        3. 부분합이 M이 되는 우측 지점을 찾기 위해 이진 탐색을 활용하면 되겠다고 생각함
    핵심 로직:
        1. 주어진 수열을 부분합으로 변환
        2. 부분합을 구하기 위한 좌측 지점을 고정하고 우측 지점을 이진 탐색으로 찾음
        3. M이 우측 지점이 존재하면 경우의 수를 카운트
*/
void bSearch() {
    int answer = 0;

	for (auto it = pSum.begin(); it < pSum.end(); it++) {
		if (binary_search(it + 1, pSum.end(), M + *it)) answer += 1;
	}

	cout << answer << endl;
}

// 2. 투포인터 활용
/*
    시간 복잡도: O(N)
    접근 방식 및 선택 근거:
        1. 수열에서 연속된 숫자의 합을 반복적으로 구해야하므로 부분합을 적용하면 되겠다고 생각함
        2. 모든 부분합을 확인하는 경우에도 단순 2중 for문으로는 시간초과가 발생할 가능성이 예상됨
        3. 자연수 기반의 부분합 배열은 다음 특징을 갖기 때문에 투포인터를 적용할 수 있다고 생각함
            a. 좌측 포인터가 증가하면 부분합 값이 감소
            b. 우측 포인터가 증가하면 부분합 값이 증가
    핵심 로직:
        1. 주어진 수열을 부분합으로 변환
        2. 좌측, 우측 포인터를 다음 규칙에 따라 이동하며 부분합이 M이 될 때마다 카운트
            2-1. "현재 부분합 > M"이면 좌측 포인터를 증가시켜 값을 감소
            2-2. "현재 부분합 <= M"이면 우측 포인터를 증가시켜 값을 증가
*/
void twoPointer() {
    int answer = 0;

    int l = 0, r = 1;
    while (r < pSum.size()) {
        int curr = pSum[r] - pSum[l];
        if (curr > M) l++;
        else if (curr < M) r++;
        else {
            answer += 1;
            r++;
        }
    }

    cout << answer << endl;
}

int main(void) {
	int num;
	
	cin >> N >> M;
	for (int i = 0; i < N; i++) {
		cin >> num;
		pSum.push_back(pSum.back() + num);
	}

    // bSearch();
    twoPointer();

	return 0;
}

