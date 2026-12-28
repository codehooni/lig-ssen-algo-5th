#include <bits/stdc++.h>

using namespace std;
//1. 핵심 로직: 파일명을 HEAD(숫자가 나오기 전까지), NUMBER(HEAD 바로 뒤의 숫자, 최대 5글자), TAIL(나머지)로 나눠서 본다.
//              getHead는 처음부터 숫자가 나오기 전까지 잘라서 소문자로 바꿔 돌려주고,
//              getNumber는 HEAD를 건너뛴 뒤 숫자를 최대 5글자까지 읽어서 stoi로 숫자로 바꿔 돌려준다.
//              cmp는 두 파일의 HEAD가 다르면 HEAD 사전 순으로, HEAD가 같으면 NUMBER가 작은 순으로 앞에 오게 한다.
//              파일명 배열을 복사한 뒤 cmp 규칙으로 stable_sort해서 그대로 돌려준다.
//2. 선택 근거: HEAD는 대소문자를 구분하지 않고 비교해야 하는데, 문자열 비교는 대문자가 소문자보다 작게 비교되므로 둘 다 소문자로 맞춘 뒤 비교했다.
//              NUMBER는 012와 12를 같게, 9를 10보다 작게 봐야 해서 문자열이 아니라 stoi로 바꾼 숫자로 비교했다.
//              TAIL은 정렬 기준에 들어가지 않으므로 따로 떼어 내지 않았다.
//              HEAD와 NUMBER가 모두 같으면 입력 순서를 유지해야 해서, 기준이 같은 것끼리 원래 순서를 지켜 주는 stable_sort를 썼다.
//              HEAD와 NUMBER를 떼어 내는 부분을 함수로 나눠서, cmp에서는 비교 규칙만 보이게 했다.
//3. 시간 복잡도: O(N log N * L) (N = 파일 수, L = 파일명 길이. 정렬 중 비교할 때마다 HEAD와 NUMBER를 떼어 냄)
string getHead(string f){
    int i = 0;
    while(i < f.size() && !isdigit(f[i]))i++;
    string head = f.substr(0, i);
    for( char &c : head){
        c = tolower(c);
    }
    return head;
}
int getNumber(string f){
    int i = 0;
    while(i < f.size() && !isdigit(f[i]))i++;
    int j = i;
    while(j < f.size() && isdigit(f[j]) && j-i<5)j++;
    return stoi(f.substr(i, j-i));    
}
bool cmp(string a, string b){
    string ha = getHead(a), hb = getHead(b);
    if(ha != hb) return ha < hb;
    return getNumber(a) < getNumber(b);
}
vector<string> solution(vector<string> files) {
    vector<string> answer = files;
    
    stable_sort(answer.begin(), answer.end(),cmp); // AI 활용
 
    return answer;
}
