#include<iostream>
#include<vector>
#include<string>
using namespace std;
/*
핵심로직 : 문자열에 폭발 문자열이 존재하는지 확인하고, 존재하면 폭발 문자열을 제거한다.
         이때 스택을 이용하여 문자열을 하나씩 넣고, 폭발 문자열의 마지막 문자와 같으면
         스택에 있는 문자열과 폭발 문자열을 비교하여 같으면 제거한다.
사용근거 : 스택을 이용하여 문자열을 하나씩 넣고, 폭발 문자열의 마지막 문자와 같으면
        
시간복잡도 : O(n)
AI사용여부 : AI보고 코드 제출하였으며, 혼자서 코드 다시 짜보고 있는 중입ㄴ디ㅏ.

*/



int main() {
	string text;
	string bomb;
	cin >> text>>bomb;
	vector<int>a;
	//vector<char>st;
	string st="";
	int n;
	n = text.size();
	int bs =bomb.size();
	for (int i = 0; i < n; ++i) {
		st.push_back(text[i]);
		int ss = st.size();
		if (st.back() == bomb.back()) {
			if (ss>=bs && !st.compare(ss -bs, bs, bomb)) {
				st.erase(ss - bs, bs);
			}
		}
	}
	if (st == "") cout << "FRULA";
	else cout << st;

}
