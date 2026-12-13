#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/*
A와 B의 부배열 목록을 먼저 작성한 뒤, 둘의 합이 T가 되는 경우를 탐색
시간 복잡도: O(N^2 + M^2) + O(M^2 log M) + O(N^2 log N + M^2 log M)
            = O(N^2 log N + M^2 log M)
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long T;
    int n, m;
    if (!(cin >> T >> n)) return 0;

    vector<long long> A(n);
    for (int i = 0; i < n; i++) cin >> A[i];

    cin >> m;
    vector<long long> B(m);
    for (int i = 0; i < m; i++) cin >> B[i];

    vector<long long> subA, subB;
    subA.reserve(1LL * n * (n + 1) / 2);
    subB.reserve(1LL * m * (m + 1) / 2);

    for (int i = 0; i < n; i++) {
        long long sum = 0;
        for (int j = i; j < n; j++) {
            sum += A[j];
            subA.push_back(sum);
        }
    }

    for (int i = 0; i < m; i++) {
        long long sum = 0;
        for (int j = i; j < m; j++) {
            sum += B[j];
            subB.push_back(sum);
        }
    }

    sort(subB.begin(), subB.end());

    long long cnt = 0;
    for (long long a : subA) {
        long long target = T - a;
        auto lo = lower_bound(subB.begin(), subB.end(), target);
        auto hi = upper_bound(subB.begin(), subB.end(), target);
        cnt += (hi - lo);
    }

    cout << cnt << '\n';
    return 0;
}
