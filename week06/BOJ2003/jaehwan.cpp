// BOJ 2003 수들의 합 2

// 1. 핵심 로직: 투포인터와 구간합을 둘 다 활용
// 2. 선정 이유: 구간합이 M이 되는 경우의 수를 모두 구해야 하기 때문에 투포인터를 이용
// 3. 시간 복잡도: O(2N)
// 인덱스 처리에 애를 먹었으며 문제 이해를 잘못해서 현우씨의 도움으로 겨우 해결했습니다;;
// 문제 이해가 중요하다는 것을 뼈저리게 깨달았습니다.

#include <iostream>
#include <filesystem>
#include <algorithm>
#include <climits>

using namespace std;

int N, M, j;

int arr[10000 + 5];
int P[10000 + 5];

void Init()
{
    cin >> N >> M;
    for(int i = 0; i < N; i++)
    {
        cin >> arr[i];
    }
    //sort(arr, arr + N);
    int sum = 0;
    for(int i = 0; i < N; i++)
    {
        sum += arr[i];
        P[i] = sum;
    }
}

void arr_print()
{
    for(int i = 0; i < N; i++)
    {
        cout << arr[i];
    }
    cout << endl;
}

int file_check()
{
    freopen("input.txt", "r", stdin);
    cout << filesystem::current_path() << '\n';
    if (freopen("input.txt", "r", stdin) == nullptr) 
    {
        cerr << "input.txt를 열 수 없습니다.\n";
        return 1;
    }
    return 0;
}

int main()
{
    //file_check();
    Init();
    int answer = 0;
    //arr_print();
    for(int i = 0; i < N; i++)
    {
        while(j < N - 1 && P[j] - P[i] + arr[i] < M) j++;
        if(P[j] - P[i] + arr[i] == M) 
        {
            //cout << "i : " << i << " j : " << j << endl;
            answer++;
        }
    }
    //
    cout << answer;
    return 0;
}