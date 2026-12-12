#include <iostream>
#include <algorithm>

using namespace std;

/*
고정된 구간의 합을 검색해야하므로, 슬라이드 윈도우로 맨 앞과 맨 뒤를 갱신하여 검색한다.

*/


#define MAX_NUM 100000

int N, M;
int numList[MAX_NUM];

int printSum(void) {
    int sum = 0;
    for (int i = 0; i < M; i++) sum += numList[i];
    int maxsum = sum;
    for (int i = 0; i < N - M; i++) {
        sum -= numList[i];
        sum += numList[i + M];
        //cout << sum << " ";
        maxsum = max(sum, maxsum);
    }
    return maxsum;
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
