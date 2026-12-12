#include <iostream>
#include <algorithm>
using namespace std;
// 시간 복잡도 : O(N)

void input(int& N,int& K,int sum_list[100001]){
    cin >> N >> K;
    int temp;
    for (int i=1;i<=N;i++){
        cin >> temp;
        sum_list[i]=sum_list[i-1]+temp;
    }
}

//sum_list의 0~N번 인덱스가 :answer 값 보유. [K]-[0], [K+1]-[1], ... [N]-[N-K] 검사.
int maxsum(int N,int K,int sum_list[100001]){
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