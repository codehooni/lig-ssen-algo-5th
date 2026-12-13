#include<iostream>
#include <vector>

using namespace std;
/*
핵심로직 : 구간합을 이용하여 입력받을 때 구해놓고, 이후 i~j까지의 합을 구할때 sum[j]-sum[i-1]을 이용하여 구간합을 구함
사용근거 : 맨처음에 함수만들어서 굴렸더니 n*m이라 시간초과가 나서 구간합이라는걸 써보니 풀렸습니다.
시간복잡도 : O(n+m)
*/
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n = 0, m = 0;
	cin >> n >> m;
	vector<long long>num(n+1);
	vector<long long>sum(n + 1);
	for (int i = 1; i <= n; ++i) {
		cin >> num[i];
		sum[i] = sum[i-1] + num[i];
	}

	for (int x = 0; x < m; ++x) {
		int i, j;
		cin >> i >> j;
		cout << sum[j]-sum[i-1]<<"\n";
	}

}