#include <iostream>
#include <cmath>
#define MAX_N (100000 + 2)

using namespace std;

/*
 1. 핵심 로직 : 슬라이딩 윈도우를 갱신하면서, 연속되는 수열의 합을 구한다.
 2. 선택 근거
    1) 알고리즘
        a. 수열에서 연속된 수를 더하는 크기가 정해져 있으므로 자연스럽게 슬라이딩 윈도우를 떠올렸다. 
    2) 자료구조
        a. 수열을 저장할 배열: 정적 int 배열 -> 크기가 작은 크기로 정해져있고, 수의 범위가 int 범위이므로
 3. 시간 복잡도 : O(N)
*/

/*
1. 매일 아침 9시에 측정한 온도
2. 어떤 정수의 수열
3. 연속적인 며칠 동안의 온도 합이 가장 큰 값
*/

int arr[MAX_N] = { 0 };

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("test.txt", "r", stdin);

    int N, K;
    cin >> N >> K;

    int sum = 0;
    for (int i = 0; i < N; ++i)
    {
        cin >> arr[i];
        // 1. 윈도우 사이즈만큼 합을 구한다.
        if (i < K) sum += arr[i];
    }

    int max_val = sum;

    // 2. 슬라이딩 윈도우 합을 갱신한다.
    for (int i = K; i < N; ++i)
    {
        sum -= arr[i - K];
        sum += arr[i];
        max_val = max(max_val, sum);
    }

    cout << max_val << '\n';

    return 0;
}