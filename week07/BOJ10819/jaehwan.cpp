//BOJ 10819 차이를 최대로

// 1. 핵심 로직: 0 ~ N-1 의 값들로 순열을 구현하여 모든 식을 대조한 다음 최댓값 추출
// 2. 선정 이유: N이 최대 8이기 때문에 백트래킹으로 모든 경우의 수를 만들어도 시간초과가 나지 않을 것 같아서
// 3. 시간복잡도: O(N * N!)
#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

int N, M;
int max_ = -2000;

bool vis[10];
int arr[10];
int A[10];

int Sum()
{
    int sum = 0;
    for(int i = 0; i < N - 1; i++)
    {
        sum += abs(A[arr[i]] - A[arr[i + 1]]);
    }
    return sum;
}

void Recur(int k)
{
    if(k >= N)
    {
        int temp = Sum();
        max_ = max(temp, max_);
        return;
    }
    for(int i = 0; i < N; i++)
    {
        if(!vis[i])
        {
            arr[k] = i;
            vis[i] = true;
            Recur(k + 1);
            vis[i] = false;
        }
    }
}

int main()
{
    cin >> N;
    for(int i = 0; i < N; i++)
    {
        cin >> A[i];
    }
    Recur(0);
    cout << max_;
    return 0;
}