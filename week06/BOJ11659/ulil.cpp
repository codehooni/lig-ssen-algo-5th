#include <bits/stdc++.h>
using namespace std;
//1. 핵심 로직: 수를 입력받으면서 prefix[k]에 1번부터 k번까지의 합(누적 합)을 미리 저장한다.
//              prefix[k]는 바로 앞까지의 합 prefix[k - 1]에 지금 수를 더해서 구한다.
//              i번부터 j번까지의 합은 (1~j번 합) - (1~(i-1)번 합) = prefix[j] - prefix[i - 1]로 빼기 한 번에 구한다.
//2. 선택 근거: N과 M이 최대 100,000이라, 질문마다 i부터 j까지 for문으로 더하면 최대 100억 번이 되어 시간 초과가 난다.
//              누적 합을 한 번 만들어 두면 질문마다 빼기 한 번으로 끝나서 시간 안에 들어온다.
//              배열을 1번부터 채우고 전역 배열이라 prefix[0]이 0이므로, i = 1일 때도 따로 처리하지 않아도 된다.
//              수가 최대 1,000이고 100,000개라 합이 최대 1억이어서 int로 충분하다.
//3. 시간 복잡도: O(N + M) (누적 합 만들기 N번 + 질문마다 1번)

int prefix[100001];   // prefix[k] = 1번부터 k번까지의 합

int main(void){
    int N, M;
    cin >> N >> M;

    for (int k = 1; k <= N; k++) {
        int x;
        cin >> x;
        prefix[k] = prefix[k - 1] + x;    // 앞까지의 합 + 지금 수
    }

    while (M--) {
        int i, j;
        cin >> i >> j;
        cout << prefix[j] - prefix[i - 1] << "\n";   // i번부터 j번까지의 합
    }
    return 0;
}
