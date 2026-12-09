#include <iostream>
#include <vector>
#include <algorithm>
#include <map> // 시간초과를 처리하기 위해서

#define MAX_NUM (1000 + 2)

using namespace std;

/*
 1. 핵심 로직 : 구간 합 두 번 적용 후, map 조회로 합이 T가 되는 경우 찾기
 2. 선택 근거
    1) 알고리즘
        a. 부 배열의 합이라는 키워드에서 첫 번째 구간 합을 해야겠다고 생각했다.
        b. map 조회로 바로 접근하려면 요소가 정렬이 되어있어야 하는데, 부 배열의 합만으로는 정렬해서 값을 구할 수 없어서 두 번 구간합을 구하는 것을 생각했다.
        c. map 조회로 접근해야 시간 초과가 나지 않고 풀 수 있을 것 같아서 map 조회를 떠올렸다.   
    2) 자료구조
        a. A, B 첫 번째 합배열 : long long 배열 -> int 범위를 초과하고, 범위가 정해져있으므로 배열로 선정했다.
        b. A, B 두 번째 합배열 : long long map -> int 범위를 초과하기도 하고, 중복을 고려해야하고, 정렬이 필요하므로 map으로 구현했다.
 3. 시간 복잡도 : O(N² log N + M² log M)
*/

/*
1. 부배열 (연속된 배열, i j )
2. 부배열의 합
3. 정수인 두 배열
4. A의 부배열의 합 + B의 부배열의 합 == T인 모든 부 배열 쌍 (모든 부 배열 쌍?)

하나의 배열의 포인터를 고정시키고 나머지를 움직이면 될 것 같은데..

int 정수 범위를 넘어가니까 long long으로 가야겠다.

A_sum을 고정해두고 B_sum을 탐색
A_sum을 어떻게 움직일 것인지가 관건인 듯
요소 사이의 정렬은 불가함 -> 그냥 다 찍어봐야겠는데?
    
종료 조건을 어떻게 하지?
    
일단 N 시그마 + M 시그마
1000 * 1001 / 2 * 1000 * 1001 / 2
-> 초과될 것 같은데, 일단 해보고 줄일 수 있는 것은 줄여보자

부분합의 부분합까지 다 구한다음에 sort해서 투 포인터 써봐야겠다..
1000 * 1001 / 2 * 2 + 1000이면 될 듯..?
*/
long long A_sum[MAX_NUM] = { 0 };
long long B_sum[MAX_NUM] = { 0 };

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("test.txt", "r", stdin);

    long long T, n, m;

    cin >> T;
    
    cin >> n;

    // A의 구간합
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        A_sum[i] = A_sum[i - 1] + a;
    }

    // A의 구간합 구간합 구하기
    map<long long, long long> A_ssum;

    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= i; ++j)
        {
            ++A_ssum[A_sum[i] - A_sum[j - 1]];
        }
    }

    cin >> m;
    // B의 구간합
    for (int i = 1; i <= m; ++i)
    {
        int b;
        cin >> b;
        B_sum[i] = B_sum[i - 1] + b;
    }

    // B의 구간합 구간합 구하기
    map<long long, long long> B_ssum;

    for (int i = 1; i <= m; ++i)
    {
        for (int j = 1; j <= i; ++j)
        {
            ++B_ssum[B_sum[i] - B_sum[j - 1]];
        }
    }

    // 자료형 고쳐야 한다고 하네 int -> long long
    long long count = 0;

    int a_size = A_ssum.size();
    int b_size = B_ssum.size();
    int b_idx  = b_size - 1;

    // map으로 계산.. 여기까지 접근하기가 어려웠음...! 중복처리가 관건!
    for (auto &[x, cnt_a] : A_ssum)
    {
        auto it = B_ssum.find(T - x);
        if (it != B_ssum.end()) count += cnt_a * it->second;
    }

    // for (int i = 0; i < a_size; ++i)
    // {
    //     long long A = A_ssum[i];

    //     if (A + B_ssum[0] > T) break;

    //     int first_ans_idx = -1;

    //     // 값이 중복되었을 때를 다 세고 있기 때문에 시간 초과가 난다.
    //     while(1)
    //     {
    //         if (A + B_ssum[b_idx] == T)
    //         {
    //             ++count;
    //             if (first_ans_idx == -1) first_ans_idx = b_idx;
    //             if (b_idx > 0)
    //             {
    //                 --b_idx;
    //             } 
    //             else
    //             {
    //                 b_idx = first_ans_idx;
    //                 break;
    //             }
    //         }
    //         else if (A + B_ssum[b_idx] > T)
    //         {
    //             if (b_idx > 0) --b_idx;
    //             else break;
    //         }
    //         else // (A + B_ssum[b_idx] < T)
    //         {
    //             if (first_ans_idx != -1) b_idx = first_ans_idx;
    //             break;
    //         }
    //     }
    // }

    cout << count << '\n';

    return 0;
}