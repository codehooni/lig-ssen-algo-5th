#include <iostream>
#include <unordered_map>
using namespace std;

// 시간 복잡도 : O(n^2+m^2).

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

// 해시 맵 2개와 구해야 할 합계치 T로부터 경우의 수를 구하는 함수.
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