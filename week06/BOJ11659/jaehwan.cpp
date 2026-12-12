// BOJ 11659 구간 합 구하기 4

// 1. 핵심 로직: 구간합을 P배열에 따로 저장해놓고 P[j번째] - P[i번째] + arr[i번째]를 해주면 특정 구간의 합을 구할 수 있다.
// 2. 선정 이유: 구간합을 O(1)의 시간복잡도로 구하기 위해서
// 3. 시간복잡도: O(M)

#include <iostream>
#include <filesystem>
#include <algorithm>
#include <climits>

using namespace std;

int N, M, j;

int arr[100000 + 5];
int P[100000 + 5];

void Init()
{
    cin >> N >> M;
    int sum = 0;
    for(int i = 0; i < N; i++)
    {
        cin >> arr[i];
        sum += arr[i];
        P[i] = sum;
    }
    //sort(arr, arr + N);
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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    //file_check();
    Init();
    //arr_print();
    for(int k = 0; k < M; k++)
    {
        int i, j;
        cin >> i >> j;
        cout << P[j - 1] - P[i - 1] + arr[i - 1] << '\n';
    }
    return 0;
}