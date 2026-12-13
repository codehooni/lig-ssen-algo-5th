#include <iostream>
#include <vector>
using namespace std;

/*

핵심 로직
처음 K일의 온도 합을 구해서 현재 합과 최댓값에 넣는다.
구간을 하루씩 옮기면서 빠지는 날의 온도를 빼고 새로 들어오는 날의 온도를 더한다.
옮길 때마다 현재 합을 최댓값과 비교하고, 마지막에 최댓값을 출력한다.

선택 근거
연속된 K일을 하루씩 밀어 보면 앞 구간과 대부분 겹친다.
예를 들어 1~3일에서 2~4일로 옮길 때 2일과 3일은 그대로라서 1일만 빼고 4일만 더하면 된다.
구간의 길이가 처음부터 K로 정해져 있으니 합 하나를 들고 슬라이딩 윈도우로 갱신했다.
온도가 전부 음수면 가장 큰 구간 합도 음수일 수 있어서 첫 구간의 합을 최댓값으로 잡았다.

시간 복잡도
입력을 읽으면서 첫 구간의 합을 구하고, 이후 구간마다 한 번 빼고 더해서 전체 O(N)이다.

AI 활용
글 정리에 도움을 받았다.

*/

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    int result = 0;
    int cnt = 0;
    cin >> n >> m;
    vector<int> arr(n);
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
        if (i < m)
            cnt += arr[i];
    }
    result = cnt;
    for (int i = m; i < n; i++)
    {
        cnt -= arr[i - m];
        cnt += arr[i];
        if (cnt > result)
            result = cnt;
    }
    cout << result;

    return 0;
}
