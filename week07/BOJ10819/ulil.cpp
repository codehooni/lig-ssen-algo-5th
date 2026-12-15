#include <bits/stdc++.h>
using namespace std;
//1. 핵심 로직: 입력받은 수 N개를 빈 칸 arr[0]~arr[N-1]에 앞에서부터 하나씩 채워서 가능한 모든 순서(순열)를 만든다.
//              dFS(depth)는 depth번 칸 하나를 채우는 함수로, 아직 안 쓴 수(visited[i] == 0)를 그 칸에 놓고 다음 칸 dFS(depth+1)로 내려간다.
//              돌아오면 visited[i] = 0으로 되돌려서, 그 수를 다른 경우에서 다시 쓸 수 있게 한다.
//              N개를 다 채우면(depth == N) 이웃한 두 수의 차이 |arr[i] - arr[i+1]|를 모두 더하고, 지금까지의 최댓값과 비교해 더 크면 바꾼다.
//2. 선택 근거:  N이 최대 8이라 모든 순서는 8! = 40,320가지뿐이고, 하나당 계산도 7번이라 전부 해 봐도 시간이 충분하다.
//              그래서 모든 순서를 빠짐없이 만들 수 있는 DFS 백트래킹(순열)을 썼다.
//              같은 수가 여러 번 입력될 수 있어서, 값이 아니라 위치(인덱스 i) 기준으로 visited를 표시했다.
//3. 시간 복잡도: O(N! * N) (순서 N!가지마다 이웃한 차이 N-1개를 더함)

int N;
int A[8];
int arr[8];
int visited[8];
int answer = 0;

void dFS(int depth){
    if(depth == N){
        int sum = 0;
        for(int i = 0; i < N - 1; i++){
            sum += abs(arr[i] - arr[i + 1]);
        }
        if(sum > answer) answer = sum;
        return;
    }
    for(int i = 0; i < N; i++){
        if(visited[i] == 1)continue;
        visited[i] = 1;
        arr[depth] = A[i];
        dFS(depth+1);
        visited[i] = 0;
    }
}
int main(void){
    cin >> N;
    for(int i = 0; i < N; i++)cin >> A[i];
    dFS(0);
    cout << answer << endl;
    return 0;
}
