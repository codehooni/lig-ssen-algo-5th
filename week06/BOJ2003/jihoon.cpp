/*

0. 선택근거:
- Window의 크기가 변경이 되니 Two Pointer 사용

1. 아이디어:
- Two Pointer
- arr에 i와 j를 0부터 시작하고 다음을 수행한다.
    - total <= M:
        - total == M: cut++
        - j + 1 < N: total += arr[++j]
    - total > M: total -= arr[i++]
    - (j != N - 1 || total > M)인 동안 반복

2. 시간복잡도:
- O(N); N ⩽ 10,000

3. 자료구조:
- N: int
- M: long long; M ⩽ 300,000,000
- total: long long; total ≤ M + 30,000
- arr: vector<int>; num ⩽ 30,000

*/

#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Input Data
    int N;
    long long M;
    cin >> N >> M;

    vector<int> arr(N);
    for(int& a: arr) cin >> a;

    // Logic
    int i = 0, j = 0, cnt = 0;
    long long total = arr[0];
    while(j != N - 1 || total > M) {
        if(total <= M) {
            if(total == M) cnt++;
            if(j + 1 < N) total += arr[++j];
        }
        else total -= arr[i++];
    }
    if(total == M) cnt++;

    cout << cnt;

    return 0;
}