#include <string>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;
/*
핵심로직 : 드론의시작점을 기준으로 정렬 후, 현재드론이 이전드론의 범위에 포함되는지 확인하고 포함되면 범위를 늘리고, 
            포함되지 않으면 카운트를 증가시키고 현재드론을 기준으로 갱신한다.

사용근거 : d라는 시간은 어짜피 끝점을 늘리는거랑 똑같아서. 이전의 그리디 알고리즘의 문제와 유사하게 접근하였다.
            하지만, 이전문제와는 달리, 고려해야될 사항이 많았는데, 생각을 못해서 이대로 마무리하였다.

시간복잡도 : O(nlogn) - 정렬때문에

AI사용 : x

*/

int solution(vector<vector<int>> drones, int d) {
    int n = drones.size();
    sort(drones.begin(), drones.end()); //정렬됐다는 가정이없어서 정렬함.
    int cnt=1;
    int p=0;
    
    for(int i=1; i<n; i++){
        int s = drones[p][0];
        int e = drones[p][1]+d;
        int start_p = drones[i][0];
        //int end_p = drones[p][0];
        if(start_p>=s&&start_p<=e){
            e = drones[i][1]+d;
            continue; 
        }
        else{
            cnt+=1;
            p=i;
        }
                
    }
    return cnt;
}
