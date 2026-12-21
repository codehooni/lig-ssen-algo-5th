#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*

핵심 로직
입력받으면서 집이랑 치킨집의 좌표를 따로 저장한다.
mask를 전부 1로 두고 폐업할 치킨집 개수만큼 앞에서부터 0으로 바꾼다.
next_permutation을 돌리면서 mask가 1인 치킨집만 보고 각 집의 최소 거리를 구해서 더한다.
조합마다 구한 거리의 합 중 최솟값을 result에 저장한다.

선택 근거
처음에는 치킨집을 하나씩 줄여가면서 진행하려고 했다. m의 의미에서 많이 헷갈렸던 문제이다..
치킨집이 5개이고 m이 2라면 3개를 폐업하고 2개를 남겨두는 모든 경우를 보면 되는 거였다.
치킨집을 더 열어둬도 각 집의 최소 거리는 커지지 않으니 딱 m개만 남기는 조합을 구했다.
치킨집이 최대 13개라 mask를 집마다 전부 확인해도 시간은 충분하다고 판단했다.

시간 복잡도
전체 치킨집이 C개, 집이 H개이고 C개 중 m개를 고르는 조합 수가 K라면
지도 입력까지 포함해서 O(n^2 + K * H * C)이다.

AI 활용
mask의 초기화와 치킨집을 조합으로 고르는 방법에 도움을 받았다. 글 정리에도 도움을 받았다.

*/

int result = 100000000;
struct Node
{
    int i, j;
    Node(int i, int j)
    {
        this->i = i;
        this->j = j;
    }
};

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<Node> house;
    vector<Node> chicken;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            int index;
            cin >> index;
            if (index == 1)
            {
                house.push_back({i, j});
            }
            else if (index == 2)
            {
                chicken.push_back({i, j});
            }
        }
    }

    vector<int> mask(chicken.size(), 1);
    for (int i = 0; i < chicken.size() - m; i++)
    {
        mask[i] = 0;
    }

    do
    {
        int sum = 0;
        for (int j = 0; j < house.size(); j++)
        {
            int num = 10000000;
            for (int k = 0; k < chicken.size(); k++)
            {
                if (!mask[k])
                    continue;
                num = min(num, abs(house[j].i - chicken[k].i) + abs(house[j].j - chicken[k].j));
            }
            sum += num;
        }
        result = min(result, sum);
    } while (next_permutation(mask.begin(), mask.end()));

    cout << result << '\n';
}
