#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

/*
 1. 핵심 로직 : 정렬 후 next_permutation을 순회하며, 최댓값을 구한다.
 2. 선택 근거
    1) 알고리즘
        a. 순서라는 말이 있었기 때문에 조합이 아닌 순열로 생각하고 문제를 풀었다.
    2) 자료구조
        a. 정수 배열 : vector -> 입력 받은 개수만큼만 정렬을 하고, permutation을 구해야 하므로 vector로 가변 배열을 생성했다.
 3. 시간 복잡도 : O(N*N!)
*/

/*
1. N(3 ~ 8)개의 정수로 이루어진 배열 A
2. 정수의 순서를 적절히 바꿔서 다음 식의 최댓값 구하기
    |A[i] - A[i+1]| + ... + |A[N-2] - A[N-1]|

우선 permutation으로 구하자. 순서라는 말이 있으니 순열이다.
다만 중복이 있을 것 같은 순열인데..
*/

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("test.txt", "r", stdin);

    int N;
    cin >> N;

    vector<int> A(N, 0);

    for (int i = 0; i < N; ++i)
    {
        cin >> A[i];
    }

    int answer = 0;

    sort(A.begin(), A.end());

    do
    {
        int sum = 0;
        int prev = A.front();

        for (int x : A)
        {
            sum += abs(prev - x);
            prev = x;
        }

        answer = max(sum, answer);
    }
    while (next_permutation(A.begin(), A.end()));

    cout << answer << '\n';

    return 0;
}