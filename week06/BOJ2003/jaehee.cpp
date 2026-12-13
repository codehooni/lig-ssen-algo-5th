
#include<iostream>
#include<vector>
using namespace std;
/*
핵심로직 : 투포인터, 반복문 2개에서 i랑 end를 각각 포인터 하나씩으로 두고, e가 조건에 맞을때마다 앞으로 진행하면서
            합에 원소들을 하나씩 더하고, 합이 M이상일때 앞의 i번째원소를 하나씩 빼면서 i를 땡겨옴
            이때 M을 찾을때마다 cnt를 +1씩하여 갯수를 셈 
사용근거 : 기존에 이중반복문으로 푸니까 통과했었는데, 투포인터 개념을 보니까 투포인터를 사용하면 시간복잡도를 눈에띄게 
            줄일 수 있는걸 확인하였고, 그 개념을 보면서 풀었습니다.
시간복잡도 : O(N)
AI사용여부 : 투포인터 개념을 AI로 보면서 학습하면서 풀었습니다.
            투포인터 개념은 포인터 두개를 두고 하나씩 옮겨가면서 답을 찾는
            이전에 C로 BFS배울때 큐만들때 사용했던 front랑 rear같은 느낌을 많이 받았습니다.
            하지만 막상 문제를 처음봤을땐 이중반복만 생각나서 그렇게 풀었다가 시간복잡도가 O(N^2)인걸보고
            투포인터를 공부하게 되었습니다.

*/
int main() {
    int N;
    long long M = 0;
    cin >> N >> M;
    int sum = 0;
    int cnt = 0;
    vector<int>arr(N + 1);

    for (int i = 1; i <= N; ++i) {
        cin >> arr[i];
    }
    int end = 0;
    for (int i = 0; i < N; ++i) {    //i N번돔(i라는 포인터)
        while (end < N && sum < M ) {  //이때, end라는 포인터 <<이렇게 두개의 포인터, 
            sum += arr[end];
            end++;
        }
        if (sum == M) cnt++;
        sum -= arr[i];
    }
    cout << cnt;
}