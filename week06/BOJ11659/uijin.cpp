#include <iostream>
using namespace std;
// 접근 방식 : N개의 입력값으로부터 길이 (N+1)의 구간합 배열 생성.
//              주어진 M개의 입력 구간에 대해 구간합의 차이값을 출력.
// 시간 복잡도 : O(N+M).
// 자료 구조 :
// - int : N, M
// - int[] : sum_arr

int main(){
    cin.tie(nullptr);
    
    int N,M;
    cin >> N >> M;
    int sum_arr[100001]={0};
    
    for (int i=1;i<=N;i++){
        int temp;
        cin >> temp;
        sum_arr[i]=sum_arr[i-1]+temp;
    }
    
    for (int j=1;j<=M;j++){
        int first,last;
        cin >> first >> last;
        cout << sum_arr[last]-sum_arr[first-1] << '\n';
    }
    return 0;
}