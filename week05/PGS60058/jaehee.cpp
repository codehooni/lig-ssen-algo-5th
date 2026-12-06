#include <string>
#include <vector>
using namespace std;
/*
    핵심로직:문자열이 균형잡히는지 확인하면서 u/v로 분리하고, 만약 u가 올바르다면 v에 똑같은과정을 한후 u에붙여서 반환,
            그리고 아니라면, 
            4-1. 빈 문자열에 첫 번째 문자로 '('를 붙입니다. 
            4-2. 문자열 v에 대해 1단계부터 재귀적으로 수행한 결과 문자열을 이어 붙입니다. 
            4-3. ')'를 다시 붙입니다. 
            4-4. u의 첫 번째와 마지막 문자를 제거하고, 나머지 문자열의 괄호 방향을 뒤집어서 뒤에 붙입니다. 
            4-5. 생성된 문자열을 반환합니다.
            해당조건을 실행하며, 재귀를 이용하여  반복한 후, 반환한다.

    사용근거:문제 자체에서 재귀를 사용하라고 명시해주기도 하였고, 
            괄호 문제이다 보니 스택이나 재귀를 활용해야된다는건 느껴졌다.
            하지만 재귀를 사용하는데 어색하여 어려움을 겪었다.
            
    시간복잡도 : O(n^2)
    AI사용여부 : 구현하다가 막혔던 부분이 val(올바른지 체크하는 부분)이었습니다. 해당부분 때문에 자꾸 이상한 결과가 출력되어
                AI의 도움을 받았었습니다.(알고보니 아래 조건에 val!=1할걸 val==1해놓아서 안되던거였습니다...)


*/
string procedure(string p){
    int cnt = 0;
    bool val=0;
    string u;
    string v;
    int i=0;
    if(p.empty()) return "";
    
    do{
        if(p[i]=='('){ 
            cnt+=1;
            u+=p[i];
        }
        else if(p[i]==')'){
            cnt-=1;
            u+=p[i];
        } 
        if(cnt==-1) val=1;
        i+=1;
    }while(cnt!=0); //처음으로 균형잡히는거 확인하기&u만들기
    
    for(int i=u.size(); i<p.size(); ++i){
        v+=p[i];
    }//v만들기
        
    if(val!=1) return u+procedure(v); 
    
    //과정
    string answer="(" + procedure(v)+")";
    string tmp;
    for(int i=1; i<u.size()-1; ++i){
        if(u[i]=='(') tmp+=')';
        else tmp+='(';
    }
    answer+=tmp;
    return answer;
    
    
}

string solution(string p) {
    
    return procedure(p);
    
    
    
    
}