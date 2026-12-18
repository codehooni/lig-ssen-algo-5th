#include <iostream>
#include <string>
using namespace std;

// 접근 방법 : 
// 스택 방식을 사용. 신규 문자열에 입력 문자열의 앞자리부터 한 글자씩 추가한다.
// 갱신한 문자열의 뒷자리를 검사해서 폭발 문자열이 있으면 그 길이만큼 삭제한다.
// 자료구조 : 
// string을 스택처럼 사용하여 문자의 추가 및 삭제를 수행.
// 시간 복잡도 : 
// O(N*M).      N : 입력 문자열의 길이, M : 폭발 문자열의 길이.

int main(){
    string full_text,bomb;
    cin >> full_text >> bomb;
    
    const int bomb_length=bomb.size();
    int word_length=0;
    
    string answer="";
    for (char c:full_text){
        answer+=c;
        word_length++;
        
        if (bomb_length <= word_length && answer.substr(word_length-bomb_length,bomb_length)==bomb){
            answer=answer.erase(word_length-bomb_length , bomb_length);
            word_length-=bomb_length;
        }
    }
    
    if (answer.empty()){
        cout << "FRULA";
    }else{
        cout << answer;
    }
    
    return 0;
}