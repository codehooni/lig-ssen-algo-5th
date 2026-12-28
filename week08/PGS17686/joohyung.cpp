#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;
/*
 알고리즘: 정렬
 직관: C++ algorithm header 파일에 존재하는 sort 함수에서 compare 함수만 문제 조건에 맞게 수정하면 가능할 것 같아서 적용해봄
 주의사항: Compare 함수 구현 시 동점이 되는 구간은 포함하지 않게 설정하는 것이 중요함. 추가로 stable_sort라는 함수를 활용해야 중복되는 값인 경우의 원래 순서를 유지할 수 있음.
 
*/
bool Compare(const string &a, const string &b){
    string HEAD_a, HEAD_b;
    
    string NUMBER_a,NUMBER_b;
    
    int idx_a;
    for (idx_a=0;idx_a<a.size();idx_a++){
        if (a[idx_a]>='0' && a[idx_a]<='9'){
            break;
        }
        HEAD_a+=toupper(a[idx_a]);
    }
    
    int idx_b;
    for (idx_b=0;idx_b<b.size();idx_b++){
        if (b[idx_b]>='0' && b[idx_b]<='9'){
            break;
        }
        HEAD_b+=toupper(b[idx_b]);
    }
    
    while(idx_a < a.size() && NUMBER_a.size()<5){
        if (a[idx_a] < '0' || a[idx_a] > '9') break;
        
        NUMBER_a+=a[idx_a];
        idx_a++;
    }
    
    while(idx_b<b.size() && NUMBER_b.size()<5){
        if (b[idx_b]<'0' || b[idx_b]>'9') break;
        
        NUMBER_b+=b[idx_b];
        idx_b++;
    }
    
    if (HEAD_a != HEAD_b) {
        return HEAD_b > HEAD_a;
    }
    
    return stoi(NUMBER_b) > stoi(NUMBER_a);
}
vector<string> solution(vector<string> files) {
    stable_sort(files.begin(),files.end(),Compare);
    return files;
}