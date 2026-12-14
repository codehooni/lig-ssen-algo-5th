#include <iostream>
#include <vector>
using namespace std;

/*

핵심 로직
start_index는 구간의 시작이고 last_index는 다음에 더할 위치다.
현재 합이 M보다 작으면 오른쪽 수를 하나 더한다. M 이상이면 왼쪽 수를 하나 뺀다.
합이 M과 같을 때는 왼쪽 수를 빼기 전에 정답 개수를 올린다.
오른쪽 끝까지 갔어도 합이 M 이상이면 왼쪽을 계속 줄이고, 합이 M보다 작아지면 끝낸다.

선택 근거
이 문제는 수가 전부 양수라서 오른쪽으로 구간을 늘리면 합이 커지고, 왼쪽을 줄이면 합이 작아진다.
합이 M보다 큰 상태에서 오른쪽 수를 더 붙여 봐도 계속 커지니까 이때는 왼쪽을 줄이면 된다.
반대로 합이 M보다 작으면 왼쪽을 더 줄일수록 작아져서 오른쪽을 늘려야 한다.
어느 쪽을 움직이면 되는지 현재 합만 보고 정할 수 있어서 투 포인터를 썼다.
마지막 수를 더한 직후에도 왼쪽을 줄이다 보면 M이 될 수 있어서 합부터 확인했다.

시간 복잡도
두 포인터가 각각 오른쪽으로 최대 N번 움직여서 전체 O(N)이다.

AI 활용
글 정리에 도움을 받았다.

*/

int solution(int *arr, int n, int m)
{
    int start_index = 0;
    int last_index = 0;
    int result = 0;
    int cnt = 0;

    while (true)
    {
        if (result >= m)
        {
            if (result == m)
                cnt++;
            result -= arr[start_index];
            start_index++;
            continue;
        }

        if (last_index == n)
            break;
        result += arr[last_index];
        last_index++;
    }

    return cnt;
}

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> arr(n);

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    cout << solution(arr.data(), n, m);

    return 0;
}
