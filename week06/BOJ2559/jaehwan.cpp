// BOJ 2559 수열 

// 1. 핵심 로직: 슬라이딩 윈도우를 이용해서 온도의 합의 최대값을 구함.
// 2. 선정 이유: 정해진 구간의 구간합들 중 최대를 가려내는 것이기 때문에 슬라이딩 윈도우가 최적이라고 생각
// 3. 시간 복잡도: O(N)


#include <iostream>
#include <filesystem>
#include <algorithm>
#include <climits>

using namespace std;

int N, K, sum, max_;
int arr[100000 + 5];

void Init()
{
    cin >> N >> K;
    for(int i = 0; i < N; i++)
    {
        cin >> arr[i];
    }
    for(int i = 0; i < K; i++)
    {
        sum += arr[i];
    }
    max_ = sum;
}

void arr_print()
{
    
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
    int en = K;
    int st = 0;
    //cout << "sum : " << sum << endl;
    while(en < N)
    {
        sum -= arr[st++];
        sum += arr[en++];
        //cout << "sum : " << sum << endl;
        if(sum > max_)
        { 
            //cout << "max : " << max_ << endl;
            max_ = sum;
        }
    }
    cout << max_;
    return 0;
}