#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
#define MAX 1001
/*
핵심로직:누적합, 구간합, 투포인터를 사용하여
		구간합을 구하여 벡터에 집어넣은 후, 정렬하여 투포인터를 사용하여 합이 t가되는 경우를 찾는다.
		이때 합이 t가 되는 경우, 해당 경우가 중복된 횟수를 세어 경우의 수(조합) 만큼 cnt를 증가시킨 후 지속한다.
사용근거: 문제부터가 구간합끼리의 합을 구하는 문제이다 보니 누적합, 구간합을 사용하는 문제일 수 밖에 없다고 생각하였다.
		또한 두 배열이 따로 인덱스를 가져야 하다보니 투포인터를 사용하여야 되겠다고 생각하였따. 
		하지만 투포인터의 개념이 부족하여 투포인터를 사용하여 합이 t가 되는 경우를 찾는 방법이 좀 난해하였다.
		일반적으로 푸니까 시간복잡도가 너무 났다.
시간복잡도:O(N^2logN)
AI사용여부: 맨처음에 풀때 결과가 바로나오길래 오? 했지만 역시나 시간초과가 떠서 고민을 해보다가 시간 줄이는 법을 모르겠어서 사용하였습니다.
			두 배열을 투포인터를 이용하여 합이 t가되는 경우까진 이해했지만, 중복된 횟수를 찾아서 그 만큼 경우의 수를 구하는 건 생각지도 못하였기에
			AI의 설명을 들으며 풀었습니다.

*/
int main() {
	long long t;
	int n;
	int m;
	long long cnt = 0;
	cin >> t >> n;
	int arr1[MAX] = { 0 };
	int sum1[MAX] = { 0 };
	int arr2[MAX] = { 0 };
	int sum2[MAX] = { 0 };



	for (int i = 1; i <= n; ++i) {
		cin >> arr1[i];
		sum1[i] = sum1[i - 1] + arr1[i];

	}
	cin >> m;

	for (int i = 1; i <= m; ++i) {
		cin >> arr2[i];
		sum2[i] = sum2[i - 1] + arr2[i];
	}


	vector<long long>total1;
	//total1.reserve(n * n);
	vector<long long>total2;
	total2.reserve(m * m);
	for (int i = 1; i <= n; ++i) {
		for (int j = i; j <= n; ++j) {
			total1.push_back(sum1[j] - sum1[i - 1]);
		}
	}
	for (int i = 1; i <= m; ++i) {
		for (int j = i; j <= m; ++j) {
			total2.push_back(sum2[j] - sum2[i - 1]);
		}
	}
	sort(total1.begin(), total1.end());
	sort(total2.begin(), total2.end());
	long long e1 = 1, e2 = 0;
	int sum = 0;
	long long num = total2.size()-1;
	int l=0, r=num;
	while (l<total1.size() && r>=0) {
		if (total1[l] + total2[r] < t) {
			l++;
		}
		else if (total1[l] + total2[r] > t) {
			r--;
		}
		else {
			int x = total1[l];
			int y = total2[r];
			long long n_cnt1 = 0;
			long long n_cnt2 = 0;

			while (l < total1.size()&&total1[l] == x) {
				n_cnt1 += 1;
				l++;
			}
			while (r >= 0&&total2[r] == y) {
				n_cnt2 += 1;
				r--;
			}
			cnt+=(n_cnt1*n_cnt2);
		}
		if (l > total1.size() - 1 || r < 0) break;
	}

	cout << cnt;

}