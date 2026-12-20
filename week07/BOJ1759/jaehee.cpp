#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
/*
핵심로직 : next_permutation을 이용하여 문자열 조합을 구한다.
         이때 만든 문자열에 모음이 1, 자음이 2개이상 인지 확인해야 함으로
        find(c)함수를 이용하여 모음인지 확인하고 맞는경우 모음을, 아닐경우 자음을 카운팅하여 
        조건에 맞을경우 출력한다.
사용근거 : next_permutation을 이용하여 조합을 구하는 방법은 이번주에 배웠으므로 사용하였으며
            find함수는 모음을 체크하기 위하여 사용하였다.
시간복잡도 : O(nlogn) + O(n!)
AI사용여부 : find 함수라는걸 있는지 ai를 통해 알게되었다. 사용법도 알게되었다.

*/

int main() {
	int L, C;
	vector<char>word;
	
	cin >> L >> C;
	vector<int>mask(C, 1);
	fill(mask.begin(), mask.begin()+L, 0);

	char x;
	for (int i = 0; i < C; ++i) {
		cin >> x;
		word.push_back(x);
	}
	sort(word.begin(), word.end());
	
	do {
		string temp = "";
		for (int i = 0; i < C; ++i) {
			if (!mask[i]) temp += word[i];
		}

		int vowel = 0, consonant = 0;
		for (char c : temp) {
			if (string("aeiou").find(c) != string::npos) vowel++;
			else consonant++;
		}
		if (vowel < 1 || consonant < 2) continue;

		cout << temp;
		cout << '\n';
	} while (next_permutation(mask.begin(), mask.end()));

}