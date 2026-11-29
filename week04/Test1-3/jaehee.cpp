#include <string>
#include <vector>
#include<iostream>
using namespace std;
/*
핵심로직 : 숫자가 나오면 temp라는 문자열에 넣고 [가 나오면 정수화 하여 벡터에 저장,
            이후 글자가 나올경우 알파벳은 문자열화로 따로 저장,
            ]가 나오면 현재 글자를 문자열화 시킨게 있는상황에선 닫으면서 벡터에 넣는데,
            마지막인경우 글자는 바로 집어넣는다.
            이후 벡터를 문자열화시켜서 반환한다.
    
사용근거 : 시험칠땐 숫자를 어떤식으로 넣어야될지 모르겠어서 못풀었는데
            두자리 수가 나올경우때문에 문자열에 넣고stoi사용하였습니다.  
            이후 숫자를 문자열에넣고 정수화 시키니까 어느정도 해결되어서 
            문제대로 구현을 해보았는데, 고려안한 케이스가 좀 많더라구요..
            고려해보다가 못끝냈습니다.

시간복잡도 : O(n^2)

AI사용 : x
*/

string solution(string code) {
    int n = code.size();
    string num;
    string let;
    string answer;
    int t_n = 1;
    vector<string>letter;
    vector<int>temp;
    string temp_let;
    //temp.push_back(t_n);
    for(int i=0; i<n; ++i){
        if(code[i]>='0'&&code[i]<='9'){
            num+=code[i];
        }

        if(code[i]>='a' && code[i]<='z' || code[i]>='A' && code[i]<='Z'){
            let+=code[i];
            
            if(i==n-1){
                letter.push_back(let);
            }
        }

        if(code[i]=='['){
            t_n = num.empty() ? 1:stoi(num);
            num="";
            temp.push_back(t_n);

            if(temp.size()==1){
                answer+=let;
                let="";
            }

            
            if(!let.empty()){
                letter.push_back(let);
                let="";
            }
        }

        if(code[i]==']'){
            int t = temp.back(); //숫자 빼서 가져오기
            temp.pop_back();

            if(let.empty()){
                for(const auto&s : letter){ 
                    let += s;
                }
                letter.clear();
            }

            for(int i=0; i<t; ++i){
                temp_let+=let;
            }

            letter.push_back(temp_let);
            let="";
            temp_let="";
        }

        
    }
    for(const auto&s : letter){
        answer +=s;
    }
    return answer;
}