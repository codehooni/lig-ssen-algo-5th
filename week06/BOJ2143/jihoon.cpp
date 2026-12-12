/*

0. 선택근거:
- 부분합을 미리 구하고 그걸 반복문으로 모두 순회하며 구하려고 하니 시간복잡도가 O(N!M!)이 나와서 포기
- 이후 T_a에 S_a로 만들 수 있는 경우의 수를 저장하려 했으나 이건 위처럼 부분합을 사용하는 의미가 없다.
- 그러다가 S_a와 S_b를 투 포인터로 순회 하면 O(NM)으로 가능하다고 생각이 들었다.

- AI 활용:
    - 1시간 동안 투 포인터로 풀다가 막혀서 분석을 요청했다.
    - 원소에 음수가 있어 단조성이 깨지므로 투 포인터는 불가능하다는 점을 알게 됐다.
    - 전체 쌍을 보는 복잡도는 O(N!M!)이 아니라 O(N^2 M^2)이라는 점을 교정받았다.
    - "A로 만들 수 있는 합의 개수를 저장 → B와 매칭해 곱한다"는 아이디어는 직접 냈고, 정답 방향임을 확인받았다.
    - 구현은 직접 했고, 리뷰로 다음 버그를 찾았다.
        - S_A 크기 n → n + 1
        - 구간합 루프 범위 i < n → i <= n
        - B 루프에 A 코드를 복붙해서 생긴 n/m, S_A/S_B 혼동
        - answer 오버플로우 → long long (최대 약 2.5e11)
        - T - a 오버플로우 → T를 long long으로
        - count + [] 이중 탐색 → find

1. 아이디어:
- two pointer를 두개?
- 기본 투포인터를 사용할 때는 합이 작을 때 j만 증가 시켰다.
- two pointer를 두개 사용하여 합이 작을 때 brr의 j를 먼저 증가 시킨다.
- 그러다 합이 크면 마찬가지로 brr의 i를 증가시킨다.
- i == j == m - 1 이 되면 arr의 j를 증가시킨다.

- 포기하고 이제 sumA와 cntB를 만들어 놓고 sumA를 순회하며 cntB와 더해서 T가 되는 숫자를 찾으려 한다.
- 먼저 sumA를 만든다. O(N^2)
- 그 뒤 cntB를 만든다. O(M^2)
- sumA를 돌면서 cntB와 합이 T이면 cntB만큼 answer에 더한다.

2. 시간복잡도:
- O(N^2 + M^2); N ⩽ 1e3, M ⩽ 1e3

3. 자료구조:
- arrA: vector<int>
- sumA: vector<int>
- cntB: unordered_map<int>

- total: int; -2e9 ⩽ total ⩽ 2e9
*/

#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Input Data
    long long T;
    cin >> T;

    int n;
    cin >> n;
    vector<int> S_A(n + 1), sumA;
    for(int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        S_A[i] = S_A[i - 1] + x;
    }
    for(int i = 1; i <= n; i++)
        for(int j = i; j <= n; j++)
            sumA.push_back(S_A[j] - S_A[i - 1]);

    int m;
    cin >> m;
    vector<int> S_B(m + 1);
    for(int i = 1; i <= m; i++) {
        int x; 
        cin >> x;
        S_B[i] = S_B[i - 1] + x;
    }
    unordered_map<long long, int> cntB;
    for(int i = 1; i <= m; i++)
        for(int j = i; j <= m; j++)
            cntB[S_B[j] - S_B[i - 1]]++;

    /* L O G I C */
    long long answer = 0;
    for(auto& a: sumA) {
        auto it = cntB.find(T - a);
        if(it != cntB.end()) answer += it->second;
    }

    cout << answer;

    return 0;
}