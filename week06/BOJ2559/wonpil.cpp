#include <iostream>
#include <algorithm>

using namespace std;
int N, K;
int temp[100002];
/*
2 <= N <= 100,000
1 < K < N

핵심로직: 슬라이딩 윈도우
선택근거: 
1. 주어진 수열에서 정해진 윈도우크기 별 요소의 합 중 최댓값을 구하는 문제이기 때문

겪었던 문제: 배열의 범위를 널널하게 잡아서 오히려 종료조건이 조금 어긋났음에도 불구하고 인덱스 에러가 발생하지 않아 오답이 발생하였습니다.

*/

void input_data(){
    cin >> N >> K;
    for (int i = 0; i < N; i++){
        cin >> temp[i];
    }
}

void find_max(){
    int cur = 0;
    int max_temp;
    int *x = temp;
    int *y = temp + K - 1;
    for (int i = 0 ; i < K; i++){
        cur += temp[i];
        max_temp = cur;
    }
    
    while(!(y++ == temp + N - 1)){
        cur  = cur - (*x) + (*y);
        x++;
        max_temp = max(max_temp, cur);
    }
    cout << max_temp;
    
}

int main(void){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    input_data();
    find_max();
}