#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#define MAX_N (50 + 2)
#define MAX_M (13 + 2)

using namespace std;

/*
 1. 핵심 로직 : 집과 치킨집의 좌표를 저장하고, 치킨집의 좌표를 조합하면서 도시의 치킨거리가 최소가 되도록 값을 갱신한다.
 2. 선택 근거
    1) 알고리즘
        a. 몇 개만 선택한다고 했고, 치킨 집들 간의 순서는 상관없으므로 조합을 선택했다.
    2) 자료구조
        a. 집, 치킨 집 같은 경우에 순차적으로 몰아서 들어오는 것이 아니고, 들어올때마다 저장하므로 편리하게 벡터(동적 배열)를 사용하였다.
        b. distance 같은 경우에도 매번 생성하고 초기화해서 사용하기에는 정적배열보다 벡터가 편해서 사용하였다.
 3. 시간 복잡도 : O(N^2 + cCm * M * H)
*/

/*
1. 크기가 NxN인 도시
2. 1x1인 크기의 칸
3. 각 칸은 빈 칸, 치킨집, 집
5. (r,c) 1부터 시작
6. 치킨 거리 -> 가장 가까운 치킨 집과의 거리
7. 일부 폐업
8. 도시의 전체 치킨 거리를 구해야 함.
-> 몇 개만 선택
-> 치킨집 조합으로 선택
*/

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    freopen("test.txt", "r", stdin);

    int N, M;
    cin >> N >> M;

    vector<pair<int, int>> chicken_vec;
    vector<pair<int, int>> house_vec;

    for (int i = 1; i <= N; ++i)
    {
        for (int j = 1; j <= N; ++j)
        {
            int num;
            cin >> num;

            if (num == 1) house_vec.push_back({i, j});
            else if (num == 2) chicken_vec.push_back({i, j});
        }
    }

    vector<int> mask(chicken_vec.size(), 1);
    for (int i = 0; i < chicken_vec.size() - M; ++i) mask[i] = 0;

    int sum = MAX_N * MAX_N * MAX_M;

    do
    {
        vector<int> distance(house_vec.size(), MAX_N * MAX_N);

        for (int i = 0; i < mask.size(); ++i)
        {
            if (mask[i] == 1)
            {
                for (int j = 0; j < house_vec.size(); ++j)
                {
                    distance[j] = min(distance[j], abs(chicken_vec[i].first - house_vec[j].first) + abs(chicken_vec[i].second - house_vec[j].second));
                }
            }
        }

        int temp = 0;
        
        for (int i = 0; i < distance.size(); ++i)
        {
            temp += distance[i];    
        }

        sum = min(sum, temp);
    }
    while (next_permutation(mask.begin(), mask.end()));

    cout << sum;

    return 0;
}