#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

// 접근 방식 : N개의 정수로 작성 가능한 순열 N!개를 가지고 차이 함수의 최대치를 탐색한다.
// 자료 구조 : int 배열을 저장하고 순열을 생성하기 위해 vector 사용.
// 시간 복잡도 : O(N! * N)


// N개의 정수를 벡터에 입력하고 사전 순 정렬.
void input(vector<int>& vec){
    int N;
    cin >> N;
    for (int i=0;i<N;i++){
        int temp;
        cin >> temp;
        vec.push_back(temp);
    }
    sort(vec.begin(),vec.end());
}
// int 벡터를 차이 함수에 입력한 값을 반환.
int abs_sum(vector<int> vec){
    int answer=0;
    int length=vec.size();
    
    for (int j=0;j<=length-2;j++){
        answer+=abs(vec[j+1]-vec[j]);
    }
    return answer;
}
// 모든 순열에 대한 차이 함수 값을 비교해서 최대치 반환.
int max_abs(vector<int> vec){
    int answer=abs_sum(vec);
    do{
        answer=max(answer,abs_sum(vec));
    }while(
        next_permutation(vec.begin(),vec.end())
    );
    return answer;
}

int main(){
    cin.tie(nullptr);
    
    vector<int> nums;
    input(nums);
    cout << max_abs(nums);
    return 0;
}