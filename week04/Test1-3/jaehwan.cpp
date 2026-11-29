#include <string>
#include <vector>
#include <cctype>
using namespace std;

// 시간이 부족해서 의진씨의 코드로 대체합니다.
// 1. 핵심 로직: 각 괄호에 대응하는 숫자 문자열과 내용 문자열을 구조체 배열을 이용한 스택 구현 형식으로 저장.
//              스택 방식으로 진행하며 구조체 배열을 갱신한다. 
// 2. 선정 이유: -
// 3. 시간 복잡도: O(N + K). N:입력 문자열의 길이, K:복원 과정에서 생성되는 문자열의 총 길이.


struct text_pair{
    string num = "";
    string text = "";
};

text_pair arr[30000];
int depth;
bool num_input;

string multiple(const text_pair& t){
    string answer="";
    int n=stoi(t.num);
    for (int i = 0; i < n; i++){
        answer+=t.text;
    }
    return answer;
}

string solution(string code) {
    depth=0;
    num_input=false;

    arr[0].num="";
    arr[0].text="";

    for (char c : code) {
        if (isalpha(c)){
            arr[depth].text+=c;
        }
        else if (isdigit(c)){
            if (num_input){
                arr[depth].num+=c;
            }
            else{
                depth+=1;
                arr[depth].num+=c;
                num_input=true;
            }
        }
        else if (c=='[') {
            num_input=false;
        }
        else if (c==']') {
            arr[depth-1].text+=multiple(arr[depth]);
            arr[depth].num="";
            arr[depth].text="";
            depth-=1;
        }
    }
    
    return arr[0].text;
}