#include <string>
#include <vector>
#include<iostream>
using namespace std;
/*
핵심로직 : 숫자가 나오면 temp라는 문자열에 넣고 [가 나오면 정수화 하여 벡터에 저장,
            이후 글자와 [ 상관없이 벡터(스택)에 집어넣음. ]가 나오면 temp에서 숫자 하나빼고,
            벡터에서 [가 나올때 까지 글자를 빼서 문자열에 넣고, 그 문자열을 숫자만큼 반복하여 벡터에 넣음.
    
사용근거 : 시험칠땐 숫자를 어떤식으로 넣어야될지 모르겠어서 못풀었는데
            두자리 수가 나올경우때문에 문자열에 넣고stoi사용하였습니다.  
            이후 숫자를 문자열에넣고 정수화 시키니까 어느정도 해결되어서 
            문제대로 구현을 해보았는데, 고려안한 케이스가 좀 많더라구요..
            고려해보다가 못끝냈습니다.
            //수정 완료 100점
            주형씨가 말씀하신 숫자 변환 로직은 제가 사용하려고 보니까 헷갈려서 
            공부해서 다음엔 써보도록 공부해보겠습니다.

            

시간복잡도 : O(n^2)

AI사용 : 그냥 뒤집어버리고싶다 하고 클로드한테 물어보니까 reverse라는게 있다길래 써봤습니다. 코드참고했구요.
            reverse(begin(),end())하니까 문자열을 뒤집을수 있다는 것을 배웠습니다.
            
*/

#include <string>
#include <vector>
#include<iostream>
using namespace std;


string solution(string code) {
    int n = code.size();
    string num;

    vector<int>temp;
    vector<char>letter;
    string temp_let;
    string answer;
    for(int i=0; i<n; ++i){
        if(code[i]>='0'&&code[i]<='9'){
            num+=code[i];
        }

        else if(code[i]>='a' && code[i]<='z' || code[i]>='A' && code[i]<='Z'){
            letter.push_back(code[i]);

        }

        else if(code[i]=='['){
            t_n = num.empty() ? 1:stoi(num);
            temp.push_back(t_n);
            num="";

            letter.push_back(code[i]);
        }

        else if(code[i]==']'){
            int t = temp.back(); //숫자 빼서 가져오기
            temp.pop_back();

            while(letter.back()!='['){
                temp_let += letter.back();
                letter.pop_back();
            }
            letter.pop_back();
            reverse(temp_let.begin(),temp_let.end());
            for(int j=0; j<t; ++j){
                for(const auto&x:temp_let){
                    letter.push_back(x);
                }
            }
            temp_let="";
            
        }

    }
    for(const auto&s : letter){
        answer +=s;
    }
    return answer;
}