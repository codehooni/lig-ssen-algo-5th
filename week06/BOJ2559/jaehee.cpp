
#include<iostream>
#include<vector>
using namespace std;

int main() {
	int n, k;
	cin >> n >> k;
	vector<long long> tem(n + 1);
	vector<long long> sum(n + 1);

	for (int i = 1; i <= n; ++i) {
		cin >> tem[i];
		sum[i] = sum[i - 1] + tem[i];
	}

	int max = sum[k] - sum[k-k];
	for (int i = k; i <= n; ++i) {
		int a = sum[i] - sum[i - k];
		if (max <= a) max = a;
	}
	cout << max;

}

