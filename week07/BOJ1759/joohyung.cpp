#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;


// 알고리즘: DFS (깊이 우선 탐색 혹은 조합)
// 시간 복잡도: O(C(C,L)*L)
// 사고 방식: 문자열이 정렬되어야 한다고 한 것을 보고 조합 문제라고 생각했습니다. 
// 조합에서 몇 개를 선택하는지 알 수 있으면 다중 for문으로 풀 수 있지만 가번적이기 때문에 DFS를 활용하여 구현했습니다
// 풀이 방법: 
// 1. 먼저 선택 가능한 모든 문자들을 저장한 candidates 배열에 오름차순으로 정렬
// 2. DFS 함수를 적용하면서 현재까지의 모음 개수와, 자음 개수를 누적하면서 Backtracking을 진행하였습니다
// 3. 종료 조건에서 문제의 모은 개수와 자음 개수를 만족하면 현재까지 누적한 문자열을 출력합니다
int L, C;
vector<char> candidates; // 가능한 모든 문자를 저장하는 배열
string answer; // 문자를 누적하는 문자열
void input_data() {
	cin >> L >> C;

	for (int i = 0; i < C; i++) {
		char tmp;
		cin >> tmp;
		candidates.push_back(tmp);
	}
}

bool isbowel(const char& a) {
	return a == 'a' || a == 'e' || a == 'i' || a == 'o' || a == 'u';
}
void DFS(int b_cnt, int c_cnt,int idx, int depth) { // b_cnt: 현재 모음 개수, c_cnt: 현재 자음 개수, idx: 탐색 시작 지점, depth: tree에서 깊이
	if (depth == L) {
		if (b_cnt >= 1 && c_cnt >= 2) {
			cout << answer << '\n';
		}
		return;
	}
	for (int i = idx; i <= C - L + depth; i++) {
		char cur = candidates[i];

		// 모음, 자음 구하기
		if (isbowel(cur))
		{
			b_cnt++;
		}
		else { c_cnt++; }
		answer += cur;

		// DFS 호출
		DFS( b_cnt, c_cnt, i + 1, depth+1);

		// 백트랙킹으로 원상복구
		if (isbowel(cur))
		{
			b_cnt--;
		}
		else { c_cnt--; }
		answer.resize(answer.size() - 1);
	}
}
int main() {
	// freopen("백준1759.txt", "r", stdin);
	input_data();
	sort(candidates.begin(), candidates.end()); // Step1: 후보군 문자들을 오름차순으로 정렬

	DFS(0, 0, 0, 0);

	return 0;
}


// 알고리즘: 순열
// 시간복잡도: 
// 풀이방법: mask 배열에 next_permutation을 활용하여 모든 순열의 조합을 구할 수 있었습니다.
#if 0
int main() {
	freopen("백준1759.txt", "r", stdin);
	input_data();
	
	sort(candidates.begin(), candidates.end());
	vector<bool> mask(candidates.size(), true);

	for (int i = 0; i < L; i++) {
		mask[i] = false;
	}
	
	do{
		string answer;
		int v_cnt = 0, c_cnt = 0;
		for (int i = 0; i < candidates.size(); i++) {
			if (!mask[i]) {
				char tmp = candidates[i];
				answer += candidates[i];
				if (tmp == 'a' || tmp == 'e' || tmp == 'i' || tmp == 'o' || tmp == 'u') {
					v_cnt++;
				}
				else { c_cnt++; }

			}
		}

		if (v_cnt >= 1 && c_cnt >= 2) {
			cout << answer << endl;
		}
	} while (next_permutation(mask.begin(),mask.end()));
	return 0;
}

#endif