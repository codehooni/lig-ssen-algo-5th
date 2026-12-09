#include <iostream>
#define MAX_N (10000 + 2)

using namespace std;

/*
 1. 핵심 로직 : 구간합을 구한 뒤, 투 포인터로 성립하는 값을 구한다.
 2. 선택 근거
    1) 알고리즘
        a. 수열의 연속된 구간의 합이라는 키워드에서 구간합을 떠올렸고, 합을 성립하는 조합을 구하는 것에는 투 포인터가 적합하다고 생각했다.
    2) 자료구조
        a. 합 배열: 길이가 짧으므로 합배열을 사용했다.
 3. 시간 복잡도 : O(N)
*/

/*
1. N개의 수로 된 수열 A[1] ~ A[N]
2. i에서 j번째 수까지의 합 A[i] ~ A[j] == M이 되는 경우 -> 윈도우 크기가 고정이 아니므로 투 포인터 + 구간합
*/

int sum_arr[MAX_N] = { 0 };

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("test.txt", "r", stdin);

    int N;
    long long M;
    cin >> N;
    cin >> M;

    for (int i = 1; i <= N; ++i)
    {
        int num;
        cin >> num;
        sum_arr[i] = sum_arr[i - 1] + num;
    }

    int s_idx = 0;
    int e_idx = 0;

    long long sum = 0;
    long long count = 0;

    while (s_idx <= e_idx)
    {
        int sum = sum_arr[e_idx] - sum_arr[s_idx];
        if (sum == M)
        {
            ++count;
            if (e_idx > N) break;
            ++e_idx;
        }
        else if (sum > M)
        {
            ++s_idx;
        }
        else if (sum < M)
        {
            if (e_idx > N) break;
            ++e_idx;
        }
    }

    cout << count << '\n';

    return 0;
}