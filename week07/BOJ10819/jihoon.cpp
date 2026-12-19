/*

0. 선택근거
- 단순하게 모든 경우의 수를 하면 된다고 생각했고 그 방법으로 순열이 떠올랐다.

1. 아이디어
- 그냥 Permutation 한다음 최댓값을 찾는다.

2. 시간복잡도
- O(N! x N); N ≤ 8

3. 자료구조
- v: vector<int>
- answer: int

*/

#include <iostream>
#include <algorithm>
#include <vector>
#include <cstdlib>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<int> v(n);
    for(int& e: v) cin >> e;

    sort(v.begin(), v.end());

    int answer = 0;
    do {
        int curSum = 0;
        for(int i = 0; i < n - 1; i++)
            curSum += abs(v[i] - v[i + 1]);
        answer = max(answer, curSum);
    }while(next_permutation(v.begin(), v.end()));

    cout << answer;

    return 0;
}
