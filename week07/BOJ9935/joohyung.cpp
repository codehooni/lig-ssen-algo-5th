#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <string>
using namespace std;

string src, explosives;
/*
 * 백준 9935 - 문자열 폭발
 *
 * 알고리즘: 스택
 * 시간복잡도: O(N * M)  (N: 문자열 길이 ≤ 1,000,000, M: 폭발 문자열 길이 ≤ 36)
 *             → 최악의 경우 약 3.6 × 10^7번 비교
 * 공간복잡도: O(N)
 *
 * 풀이 방법:
 *  1) 입력 문자를 하나씩 스택에 넣는다.
 *  2) 스택 길이가 폭발 문자열 길이 이상이면, 스택 맨 위 M글자가
 *     폭발 문자열과 같은지 확인한다.
 *  3) 같다면 스택에서 M글자를 pop한다.
 *     (폭발 후 새로 이어붙은 문자열도 다음 문자를 넣을 때 자연스럽게 검사된다.)
 *  4) 남은 스택이 정답이며, 비어 있으면 "FRULA"를 출력한다.
 */

void input_data() {
	cin >> src >> explosives;
}

// 스택 맨 위 M글자가 폭발 문자열과 일치하는지 확인
bool check(const string & answer) {

	const size_t m = explosives.size();
	const size_t start = answer.size() - m;
	for (int i = 0; i < m; i++)
	{
		if (answer[start+i] != explosives[i])
			return false;
	}

		return true;
}
void solution() {
	string answer;// stack으로 작동
	const size_t m=explosives.size();
	for (int i = 0; i < src.size(); i++) {
		answer.push_back(src[i]); // 
		if (answer.size() >= m && answer.back()==explosives.back() && check(answer)) { // stack의 길이가 폭팔물의 길이를 초과하는 경우 
			answer.resize(answer.size() - m);
		}
	}

	if (answer.empty())
		answer="FRULA";

	cout << answer << '\n';
	return;
}
int main() {
	// freopen("백준9935.txt", "r", stdin);
	input_data();
	solution();

	return 0;
}