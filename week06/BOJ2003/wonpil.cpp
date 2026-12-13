#include <iostream>
#include <algorithm>

using namespace std;
int N;
long long M;
int number[10002];
/*
1 <= N <= 10,000
1 <= M <= 300,000,000
0 <= A[i] <= 30,000

핵심로직: 투 포인터를 이용해서 수열의 합이 M이 되는 경우의 수(구간)을 찾는다
선택근거: 
1. 수열의 합이 M이 되는 경우 == 구간의 합이 M이 되는 경우
2. 수열의 길이가 최대 10,000이기 때문에 O(N^2)가 되면 0.5초라는 시간 제한에 걸릴 확률이 높다.

겪었던 문제:
1. 길이가 1인 경우(i == j)를 포함해야 하나 말아야 하나 헷갈렸습니다. 
2. 투포인터를 쓴다는 생각에 매몰되어 문제를 제대로 읽지 않고 주어진 수열을 정렬한 뒤 경우의 수를 구해버려 오답을 찾고 있었습니다.
3. 수열을 정렬하지 않는 방식으로 수정하였지만 포인터 이동조건은 정렬된 수열을 기준으로 작성을 해놓아서 i > j 일 때 종료를 해버려 탐색하지 못한 경우가 있었습니다.
*/

void input_data(){
    cin >> N >> M;
    for(int i = 0 ; i < N; i++){
        cin >> number[i];
    }
}

void func(){
    int* i = number;
    int* j = number + 1;
    int cnt = 0;
    int sum = *i + *j;
    if ( (*i) == M) cnt++;

    while(j != number + N){
        if(sum < M) {
            j++;
            sum += *j;
        }
        else if (sum > M){
            if(i == j){
                j++;
                sum += *j;
                continue;
            }
            sum -= *i;
            i++;
        } 
        else{
            cnt++;
            j++;
            sum += *j;
        }
    }
    cout << cnt;
}


int main(void){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    input_data();
    func();
}