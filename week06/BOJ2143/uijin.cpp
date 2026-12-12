#include <iostream>
#include <unordered_map>
using namespace std;

// 접근 방식 : 누적합 배열 내 두 원소의 차이는 해당 구간의 부분합이므로, 가능한 모든 부분합과 각각의 등장 횟수를 해시맵에 저장한다.
//          2개의 해시맵에 각각 a, T-a의 key가 존재할 경우,해당하는 value 2개의 곱은 합계 T를 만들 수 있는 경우의 수다.
// 시간 복잡도 : O(n^2+m^2).
// 자료 구조 : 
// -int : T, n, m
// -int[] : sum_array1, sum_array2
// : 누적합을 저장하여 부분합을 O(1)으로 계산하는 용도.
// -unordered_map<int,int> : map1, map2
// : 부분합별 등장 횟수를 기록하고 평균 O(1)으로 조회하기 위해 사용.
// - long long
// : 전체 경우의 수가 int 범위를 초과할 수 있으므로 Tsearch의 반환형으로 사용.

// 입력값으로부터 T,n,m에 값을 저장하고 누적합 배열 2개를 완성한다. 
void input(int& T, int& n, int& m, int sum1[],int sum2[]){
    int temp;
    cin >> T >> n;
    for (int i=1;i<=n;i++){
        cin >> temp;
        sum1[i]=sum1[i-1]+temp;
    }
    cin >> m;
    for (int j=1; j<=m;j++){
        cin >> temp;
        sum2[j]=sum2[j-1]+temp;
    }
}

// 누적합 배열 내의 두 원소 조합으로 얻을 수 있는 차이 값과 개수를 해시 맵에 저장하는 함수.
// 매개변수 : (갱신할 해시 맵, 누적합 배열, 누적합 배열의 유효 길이.)
void diff_count(unordered_map<int,int>& count_map, int sum[],int size){
    for (int first=0;first<=size-2;first++){
        for (int last=first+1;last<=size-1;last++){
            count_map[sum[last]-sum[first]]+=1;
        }
    }
}

// 해시 맵 2개와 구해야 할 합계치 T로부터 모든 경우의 수 합계를 구하는 함수.
long long Tsearch(unordered_map<int,int>& map1,unordered_map<int,int>& map2,int T){
    long long answer=0;
    for (auto [key,value]:map1){
        if (map2.count(T-key)==1){
            answer+=(long long)1 * value * map2[T-key];
        }
    }
    return answer;
}

int main(){
    cin.tie(nullptr);
    
    int T,n,m;
    int sum_array1[1001]={0};
    int sum_array2[1001]={0};
    input(T,n,m,sum_array1,sum_array2);
    
    unordered_map<int,int> map1;
    unordered_map<int,int> map2;
    diff_count(map1,sum_array1,n+1);
    diff_count(map2,sum_array2,m+1);
    
    cout << Tsearch(map1,map2,T);
    return 0;
}