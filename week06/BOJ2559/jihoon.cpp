/*

0. 선택근거:
- window의 크기가 일정하여 Sliding Window 선택

1. 아이디어:
- Sliding Window
- 처음 i와 j를 0에 둔다.
- j를 0부터 k번 이동하며 arr에 있는 값을 더한다.
- i와 j를 +1을 하며 N - K + 1번 이동하며 maxTemp 값 변경
    - arr[i]는 제거
    - arr[j]는 추가
    - maxTemp = max(maxTemp, currTemp)

2. 시간복잡도:
- K ⩽ N
- -100 ⩽ num ⩽ 100
- O(N); N ⩽ 100,000

3. 자료구조:
- arr: vector<int>
- maxTemp: int; maxTemp ⩽ 100 * 100,000 ⩽ 1e8
- currTemp: int; currTemp ⩽ 100 * 100,000 ⩽ 1e8

*/

#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<int> arr(N);
    for(int& a: arr) cin >> a;

    int currTemp = 0;
    for(int j = 0; j < K; j++) currTemp += arr[j];

    int maxTemp = currTemp;

    for(int i = 0, j = K; j < N; i++, j++) {
        currTemp += arr[j] - arr[i];
        maxTemp = max(maxTemp, currTemp);
    }

    cout << maxTemp;

    return 0;
}
