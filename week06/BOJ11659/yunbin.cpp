#include <iostream>

using namespace std;

/*

핵심 로직
sum[i]에 처음부터 i번째 수까지 더한 값을 저장한다.
i번째부터 j번째까지의 합은 sum[j]에서 i번째 앞까지 더한 sum[i - 1]을 빼서 구한다.
sum[0]을 0으로 두면 첫 번째 수부터 시작하는 구간도 같은 식으로 계산할 수 있다.

선택 근거
질의가 들어올 때마다 i부터 j까지 더하면 겹치는 구간을 계속 계산하게 된다.
1, 2, 3, 4, 5의 누적합을 0, 1, 3, 6, 10, 15로 적어 보니,
2번째부터 4번째까지의 합은 10에서 앞에 붙은 1을 빼면 된다는 게 보였다.
그래서 누적합을 한 번 만들어 두고 질의마다 두 값만 꺼내서 뺐다.

질의마다 한 번만 빼는데도 시간이 오래 걸려서 처음에는 원인을 못 찾았다.
입력과 출력 횟수도 많아서 ios::sync_with_stdio(false)와 cin.tie(nullptr)를 넣었다.
다음에도 연산량이 충분히 작아 보이면 입출력 횟수까지 같이 확인해 봐야겠다.

시간 복잡도
수 N개의 누적합을 만드는 데 O(N), 질의 M개에 답하는 데 O(M)이 걸려서 전체 O(N + M)이다.

AI 활용
글 정리에 도움을 받았다.

*/

void print_result(int *arr, int k)
{
    for (int i = 0; i < k; i++)
    {
        int n, m;
        cin >> n >> m;
        cout << arr[m] - arr[n - 1] << '\n';
    }
}
void init(int *sum, int n)
{
    sum[0] = 0;
    for (int i = 1; i <= n; i++)
    {
        int j;
        cin >> j;
        sum[i] = sum[i - 1] + j;
    }
}
int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    int sum[n + 1];
    init(sum, n);
    print_result(sum, k);
    return 0;
}
