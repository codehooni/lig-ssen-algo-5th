#include <string>
#include <vector>
using namespace std;

int balanceIndex(string s){ //p를 u와 v로 나누기 위해 인덱스를 구하는 함수
    int cnt = 0;
    for(int i=0;i<s.size();i++){
        if(s[i]=='(') cnt++;
        else cnt--;
        if(cnt==0) return i;
    }
}
bool checkString(string s){ //올바른 괄호 문자열인지 확인하는 함수, 스택 활용
    string a = "";
    for(char c:s){
        if(c=='(') a+=c;
        else{
            if(a.size()>0 && a.back()=='(') a.pop_back();
            else return false;
        }
    }
    if(a.size()==0) return true;
}

string makeString(string p){ //답을 구하기 위한 재귀함수
    if(p==""){
        return "";
    }
    
    int uv = balanceIndex(p)+1; //1. p를 u와 v로 나눈다
    string u = p.substr(0,uv);
    string v = p.substr(uv,p.size()-uv);
    
    if(checkString(u)&&checkString(v)) return p;
    
    if(checkString(u)){ //u가 올바른 괄호 문자열이라면
        u+=makeString(v); //v에 대해 재귀적으로 실행한 값의 반환값을 u에 붙여준다
        return u;
    } 
    
    else{ //u가 올바른 괄호 문자열이 아니라면
        string answer ="";
        answer+='('+makeString(v)+')'; //문제에서 시키는대로
        
        for(int i=0;i<u.size();i++){  //이것도 문제에서 시키는대로
            if(i==0||i==u.size()-1){
                continue;
            }
            else{
                if(u[i]==')') answer+='(';
                if(u[i]=='(') answer+=')';
            }
        }
        return answer;
    }  
}


string solution(string p) {   
    return makeString(p);
}