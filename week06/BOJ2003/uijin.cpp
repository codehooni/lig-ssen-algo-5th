#include <iostream>
using namespace std;
// 접근 방식 : 모든 원소가 자연수이므로 우측 확장시 구간 합은 증가하고 좌측 축소시에는 감소한다.
//        투 포인터 방식으로 구간합의 차가 M이 되는 총 개수를 반환한다.
// 시간 복잡도 : O(N).
// 자료 구조 :
// - int : N, M
// - int[] : sum_list

void input(int& N,int& M,int sum_list[]){
    int temp;
    cin >> N >> M;
    for (int i=1;i<=N;i++){
        cin >> temp;
        sum_list[i]=sum_list[i-1]+temp;
    }
}

int mcount(int N,int M,int sum_list[]){
    int answer=0;
    
    int first=0;
    int last=0;
    while (first<=N && last<=N){
        int diff=sum_list[last]-sum_list[first];
        if (diff<M){
            last++;
        }else if (diff>M){
            first++;
        }else{
            first++;
            answer++;
        }
    }
    return answer;
}

int main(){
    cin.tie(nullptr);
    
    int N,M;
    int sum_list[10001]={0};
    
    input(N,M,sum_list);
    
    cout << mcount(N,M,sum_list);
    
    return 0;
}