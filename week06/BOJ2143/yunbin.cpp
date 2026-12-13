#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*

핵심 로직
A와 B의 누적합을 만들고, 누적합 두 개를 빼서 가능한 연속 구간의 합을 전부 구한다.
두 구간 합 목록을 오름차순으로 정렬하고, A는 가장 작은 값부터 B는 가장 큰 값부터 본다.
둘을 더해서 T보다 작으면 A의 포인터를 오른쪽으로, T보다 크면 B의 포인터를 왼쪽으로 옮긴다.
T와 같으면 양쪽에서 현재 값이 연속으로 몇 개씩 나오는지 세고, 두 개수를 곱해서 정답에 더한다.

선택 근거
처음에는 구간 합을 만드는 순서대로 투 포인터를 써도 되겠다고 생각했다.
근데 시작점이 바뀌면 합이 어떤 순서로 나올지 모르고, 음수가 있으면 같은 시작점에서 구간을 늘려도 합이 작아질 수 있다.
구간 합을 모두 구한 다음에는 원래 어느 위치에서 나왔는지 따질 필요가 없어서 두 목록을 정렬했다.
정렬하고 보니 합이 작을 때는 A를 올리고, 합이 클 때는 B를 내리면 되는 게 보였다.

구현하면서 제일 막힌 건 같은 합이 여러 번 나오는 경우였다.
A에 2가 두 번, B에 3이 세 번 나오고 T가 5라면 각각 다른 구간에서 나온 값이라 총 6쌍이다.
그래서 T가 되는 값을 찾으면 같은 값끼리 묶어서 세고, 두 개수를 곱했다.
이렇게 센 쌍의 개수는 int 범위를 넘을 수 있어서 long long에 담았다.

시간 복잡도
두 배열의 길이가 각각 N, M이면 구간 합의 개수는 각각 O(N²), O(M²)이다.
정렬에 O(N² log(N + 1) + M² log(M + 1)), 투 포인터 탐색에 O(N² + M²)이 걸린다.

AI 활용
중복된 구간 합을 어떻게 세는지 몰라 구현이 막혔고, 중복 처리와 구현 전반에서 AI의 도움을 받았다.
풀이 글 정리에도 도움을 받았다.

*/

// 누적합 입력
void init(vector<int> &prefix, int n)
{
    prefix.resize(n + 1, 0);

    for (int i = 1; i <= n; i++)
    {
        int num;
        cin >> num;
        prefix[i] = prefix[i - 1] + num;
    }
}

// 모든 연속 부분 배열의 합 생성
vector<int> getSum(vector<int> &prefix)
{
    vector<int> sums;

    for (int i = 0; i < prefix.size() - 1; i++)
    {
        for (int j = i + 1; j < prefix.size(); j++)
        {
            sums.push_back(prefix[j] - prefix[i]);
        }
    }

    sort(sums.begin(), sums.end());

    return sums;
}

// 투 포인터
long long solution(vector<int> &a, vector<int> &b, int t)
{
    int left = 0;
    int right = (int)b.size() - 1;

    long long result = 0;

    while (left < a.size() && right >= 0)
    {
        long long sum = (long long)a[left] + b[right];

        if (sum > t)
        {
            right--;
        }
        else if (sum < t)
        {
            left++;
        }
        else
        {
            int aValue = a[left];
            int bValue = b[right];

            long long aCount = 0;
            long long bCount = 0;

            // A의 중복된 값 개수
            while (left < a.size() && a[left] == aValue)
            {
                aCount++;
                left++;
            }

            // B의 중복된 값 개수
            while (right >= 0 && b[right] == bValue)
            {
                bCount++;
                right--;
            }

            result += aCount * bCount;
        }
    }

    return result;
}

int main(void)
{
    int t, n, m;
    vector<int> a, b;

    cin >> t;

    cin >> n;
    init(a, n);

    cin >> m;
    init(b, m);

    vector<int> aSum = getSum(a);
    vector<int> bSum = getSum(b);

    cout << solution(aSum, bSum, t);

    return 0;
}
