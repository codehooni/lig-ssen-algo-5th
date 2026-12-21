#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

/*

핵심 로직
배열을 정렬한 후 next_permutation으로 나올 수 있는 순열을 전부 구한다.
순열마다 인접한 두 수의 차를 절댓값으로 더하고 지금까지 구한 최댓값과 비교한다.

선택 근거
수의 순서에 따라 합이 달라지고 n이 최대 8이라 모든 경우를 구해도 되겠다 싶었다.
8!이면 40320개이다. 이 정도면 각 순열에서 다시 반복문을 돌아도 충분하다고 생각했다.
next_permutation은 현재 순서에서 다음 순열을 구해주기에 처음에 정렬하는 부분을 잊지 말자.

시간 복잡도
최대 n!개의 순열에서 n개의 수를 비교하므로 O(n * n!)이다.

AI 활용
글 정리에 도움을 받았다.

*/

int main(void)
{
    int n;
    cin >> n;
    int max = 0;
    vector<int> v(n);
    for (int i = 0; i < n; i++)
    {
        cin >> v[i];
    }
    sort(v.begin(), v.end());
    do
    {
        int sum = 0;
        for (int i = 0; i < n - 1; i++)
        {
            sum += abs(v[i] - v[i + 1]);
        }
        if (sum > max)
            max = sum;
    } while (next_permutation(v.begin(), v.end()));
    cout << max;
    return 0;
}
