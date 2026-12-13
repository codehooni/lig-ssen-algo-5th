#include <iostream>
#include <vector>

using namespace std;

/*
N개의 수를 입력받으면서 1 ~ N까지의 값을 저장하면 i 부터 j까지의 합을 O(N)에 풀어낼 수 있다
*/
int N, M;
vector<int>numList;
vector<long long>sumList;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;

    numList.assign(N, 0);
    sumList.assign(N+1, 0);
    
    for (int i = 0; i < N; i++) {
        cin >> numList[i];
        sumList[i+1] = sumList[i] + (long long)numList[i];
    }

    while (M--) {
        int i, j;
        cin >> i >> j;

        cout << sumList[j] - sumList[i-1] << '\n';
    }

    return 0;
}
