#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/*
    1. 핵심 로직 : A[0]부터 A[N-1] 까지의 정렬한 각 값의 절댓값 차이의 합이 최대가 되어야 한다
                  선택하지 않은 인덱스 중 하나를 골라서 다음 값으로 정하는 백트래킹
                  arr 안의 값들을 고른 뒤, 최종 계산은 n번째 요소를 고를때만 진행한다.
                  즉, n번째 요소를 고르기 전까지는 현재까지 선택이 최선의 결과인지 확신할 수 없다.
                  
    2. 선택 근거 : 처음에는 차이값이 최대인 것들을 선정하는 방식을 생각하였으나, 최선의 결과를 보장하지 않았다.
                  또한, N의 값이 3~8로 굉장히 작으므로 재귀적으로 구해도 시간복잡도에 크게 영향을 받지 않기에 백트래킹을 사용하였다.
                  시간복잡도: O(N * N!)

*/

vector<int> arr;
int N;

// arr[i]와 arr[i+1]의 차이값 구하기
vector<int> NewArr;
int getDiff(int i) {
    return (NewArr[i] - NewArr[i+1]) > 0 ? (NewArr[i] - NewArr[i+1]) : -(NewArr[i] - NewArr[i+1]);
}

vector<bool> visited;
int MaxDiff = -1;
// 백트래킹
void getMaxDiff(int depth) {
    if (depth == N) {
        int temp = 0;
        for (int i = 0; i < N - 1; i++) temp += getDiff(i);
        MaxDiff = max(MaxDiff, temp);
        return;
    }

    int result = 0;

    for (int i = 0; i < N; i++) {
        if (visited[i]) continue;
        // NewArr에 arr[i] 삽입
        visited[i] = true;
        NewArr.push_back(arr[i]);
        // arr[i] 삽입 후 재귀호출
        getMaxDiff(depth + 1);
        // NewArr에서 arr[i] 제거
        visited[i] = false;
        NewArr.pop_back();
    }
}
int main()
{
    cin >> N;
    arr.reserve(N);
    visited.assign(N, false);
    NewArr.reserve(N);
    int temp;
    for (int i = 0; i < N; i++) {
        cin >> temp;
        arr.push_back(temp);
    }

    getMaxDiff(0);
    cout << MaxDiff;
    return 0;
}
