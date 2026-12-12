#include <iostream>
using namespace std;
// 시간 복잡도 : O(N+M).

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