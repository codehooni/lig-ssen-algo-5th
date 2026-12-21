#include <iostream>
#include <algorithm>
using namespace std;

int arr[204];
int N;
/*
핵심로직: 입력받은 배열의 순열을 구한뒤, 이를 이용하여 최댓값을 구한다.

*/

void input_data(){
    cin >> N;
    for (int i = 0 ; i < N; i++){
        cin >> arr[i];
    }
    sort(arr, arr + N);
}

int process(){
    int sum = 0 ;
    for(int i = 0; i < N-1; i++){
        sum += abs(arr[i] - arr[i+ 1]);
    }
    return sum;
}

int main(void){
    int max_val = -99999;
    input_data();
    do{
        max_val = max(max_val, process());
    }while(next_permutation(arr, arr+N));
    cout << max_val;
}
