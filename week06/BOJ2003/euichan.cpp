#include <iostream>
#define MAX_N (100000 + 2)
#define MAX_M (100000 + 2)

using namespace std;

/*
 1. 핵심 로직 : 길이가 N인 수열을 입력 받으면서 구간 합 배열을 구성함
 2. 선택 근거
    1) 알고리즘 : 자명한 구간합 문제이므로 구간합으로 접근했다. 특히 시간 제한이 1초이므로 구간합을 써야 했다.
    2) 자료구조 : 구간 합 배열 : 단순 배열 -> 크기가 100000 + 2로 크지 않으므로 정적인 배열로 선언했다. 출력 배열 : 정적 배열 -> 크기가 100000 + 2로 크지 않으므로 정적인 배열로 선언했다.
 3. 시간 복잡도 : O(N + 2 * M) = O(N + M);
*/

/*
1. 수 N개 -> i번째 수부터 j번째 수까지의 합
2. 첫 줄 수의 개수 N, 합을 구해야 하는 횟수 M
3. 둘째 줄에는 N개의 수 (1000이하 자연수)
4. 구간 i, j

바로 구현하면 될 듯
바로 합 배열만 만들면 될 듯
*/
int sum_arr[MAX_N] = { 0 };
int ans_arr[MAX_M] = { 0 };

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int N, M;

    cin >> N >> M;

    // 1) 입력 받으면서 합 배열 만들기
    for (int i = 1; i <= N; ++i)
    {
        int a;
        cin >> a;
        sum_arr[i] = sum_arr[i - 1] + a;
    }

    // 2) 답 구하기
    for (int k = 0; k < M; ++k)
    {
        int i, j;
        cin >> i >> j;
        ans_arr[k] = (sum_arr[j] - sum_arr[i - 1]);
    }

    // 3) 답 출력하기
    for (int i = 0; i < M; ++i)
    {
        cout << ans_arr[i] << '\n';
    }

    return 0;
}