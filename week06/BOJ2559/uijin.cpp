#include <iostream>
#include <algorithm>
using namespace std;
// 접근 방식 : N개의 입력값으로부터 길이 (N+1)의 구간합 배열 생성.
//              배열 내에서 인덱스 차가 K인 모든 지점을 비교하며 최대값 도출.
// 시간 복잡도 : O(N)
// 자료 구조 :
// - int : N, K
// - int[] : sum_list

void input(int& N,int& K,int sum_list[]){
    cin >> N >> K;
    int temp;
    for (int i=1;i<=N;i++){
        cin >> temp;
        sum_list[i]=sum_list[i-1]+temp;
    }
}

// 입력 배열에서 인덱스 차가 K인 모든 지점 [K]-[0], [K+1]-[1], ... [N]-[N-K] 검사.
int maxsum(int N,int K,int sum_list[]){
    int answer=sum_list[K];
    for (int j=K;j<=N;j++){
        answer = max(sum_list[j]-sum_list[j-K],answer);
    }
    return answer;
}

int main(){
    cin.tie(nullptr);
    
    int N,K;
    int sum_list[100001]={0};
    input(N,K,sum_list);
    cout << maxsum(N,K,sum_list);
    
    return 0;
}