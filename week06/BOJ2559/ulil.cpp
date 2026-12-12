#include <bits/stdc++.h>
using namespace std;
//1. 핵심 로직: 처음 K개 값의 합을 구해 첫 창문을 만들고, 그 합으로 answer를 시작한다.
//              창문을 오른쪽으로 한 칸씩 밀면서, 새로 들어오는 값(A[i])은 더하고 빠지는 값(A[i - K])은 뺀다.
//              밀 때마다 max로 지금까지의 최댓값과 비교해서 더 큰 값을 answer에 남긴다.
//2. 선택 근거: 연속된 K개로 길이가 고정되어 있어서, 창문을 한 칸 밀 때 바뀌는 건 양 끝 두 값뿐이다.
//              그래서 매번 K개를 다시 더하지 않고 더하기 한 번, 빼기 한 번으로 다음 합을 구하는 슬라이딩 윈도우를 썼다.
//              값에 음수가 있어서 answer를 0으로 시작하면 모든 합이 음수일 때 틀리므로, 첫 창문 합으로 시작했다.
//              값이 최대 100이고 100,000개라 합이 최대 1천만이어서 int로 충분하다.
//3. 시간 복잡도: O(N) (창문을 N - K번 밀고, 밀 때마다 더하기와 빼기 한 번씩)

int A[100001];

int main(void){
    int N, K;
    cin >> N >> K;
    for (int i = 0; i < N; i++) cin >> A[i];

    int sum = 0;
    for (int i = 0; i < K; i++) sum += A[i];   // 처음 K개 값의 합 (첫 창문)

    int answer = sum;                          // 첫 창문 합으로 시작
    for (int i = K; i < N; i++) {
        sum += A[i];          // 창문 오른쪽에 새로운 값 더하기
        sum -= A[i - K];      // 창문 왼쪽에서 빠지는 값 빼기
        answer = max(answer, sum);
    }

    cout << answer << "\n";
    return 0;
}
