/*

0. 선택근거:
- 질의가 최대 10만 개라 매번 더하면 O(NM)이 되니, 누적합으로 질의마다 O(1)에 답한다

1. 아이디어:
- 기본 구간합 문제
- S[k]: index 1부터 k까지의 합
- sum(i -> j) = S[j] - S[i - 1]

2. 시간복잡도:
- O(N + M): N, M ⩽ 100,000

3. 자료구조:
- arr: vector<int>
- S: vector<int>

*/

#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<int> arr(N + 1);
    vector<int> S(N + 1);
    for(int i = 1; i <= N; i++) {
        cin >> arr[i];
        S[i] = arr[i] + S[i - 1];
    }

    for(int k = 0; k < M; k++) {
        int i, j;
        cin >> i >> j;
        
        cout << S[j] - S[i - 1] << '\n';
    }

    return 0;
}
