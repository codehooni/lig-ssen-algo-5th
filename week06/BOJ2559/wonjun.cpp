#include <iostream>
#include <algorithm>

using namespace std;

/*
정해진 구간의 합들을 비교하는 문제이므로 슬라이드 윈도우를 통해서 탐색한다.
맨 앞 요소를 제거하고, 맨 뒤 요소를 추가하는 방식으로 O(N)안에 조회하여 풀 수 있다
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
