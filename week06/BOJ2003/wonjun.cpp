#include <iostream>
#include <vector>

using namespace std;

/*
투포인터로 i ~ j 구간을 각각 조절하면서 합이 M보다 작으면 j++, 합이 M보다 크면 i--로 검색한다
*/

#define MAX_NUM 10000

int N, M;
int numList[MAX_NUM];

int printSum(void) {
    int i, j, cnt;
    i = j = cnt = 0;
    int sum = numList[i];
    while (1) {
        if (sum >= M) {
            if (sum == M) cnt++;
            sum -= numList[i++];
        } else {
            if (j + 1 < N) sum += numList[++j];
            else return cnt;
        }
        //cout << i << " " << j << endl;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;

    for (int i = 0; i < N; i++) {
        cin >> numList[i];
    }

    cout << printSum();

    return 0;
}
