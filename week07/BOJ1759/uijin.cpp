#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

// 접근 방법 :
// L개의 0과 (C-L)개의 1을 사용한 이진수 문자열에 next_permutation 처리를 하면 이진수 문자열이 오름차순으로 작성된다.
// 입력된 C개의 소문자를 정렬한 뒤, 이진수 문자열의 0의 위치에 있는 소문자를 고르면 암호를 오름차순으로 출력 가능하다.
// 자료 구조 : 입력된 알파벳, 조합 탐색용 이진수 string.
// 시간 복잡도 : O(C*log C + C*nCr(C,L)). (※ nCr은 조합의 개수.)

// 문자 c를 n번 반복한 문자열을 생성하는 함수.
string multiple(int n,char c){
    string answer="";
    for (int i=0;i<n;i++){
        answer+=c;
    }
    return answer;
}
// L,C 값을 변수에 저장. 입력된 알파벳을 오름차순 정렬. 탐색에 필요한 이진수 문자열 생성.
void input(int& L,int& C,string& word_text,string& search_number){
    cin >> L >> C;
    for (int i=0;i<C;i++){
        char temp;
        cin >> temp;
        word_text+=temp;
    }
    sort(word_text.begin(),word_text.end());
    search_number=multiple(L,'0')+multiple(C-L,'1');
}
// 알파벳 문자열과 이진수 문자열에 대응하는 조합 문자열을 생성하는 함수.
string output(string word,string search){
    string answer="";
    int n=search.size();
    for (int i=0;i<n;i++){
        if (search[i]=='0'){
            answer+=word[i];
        }
    }
    return answer;
}
// 입력된 문자가 모음이면 true, 자음이면 false 반환.
bool vowel_checker(char c){
    if (c=='a'){return true;}
    if (c=='e'){return true;}
    if (c=='i'){return true;}
    if (c=='o'){return true;}
    if (c=='u'){return true;}
    return false;
}
// 생성한 조합 문자열을 탐색하며 1개 이상의 모음과 2개 이상의 자음이 확인되면 true 반환. 
bool  keyword_checker(string s){
    int v_count=0;
    int c_count=0;
    for (char c:s){
        if (vowel_checker(c)){
            v_count++;
        }else{c_count++;}
        
        if ( (1<=v_count) && (2<=c_count) ){return true;}
    }
    return false;    
}

int main(){
    cin.tie(nullptr);
    
    int L,C;
    string word_text="";    // 입력된 C자리 소문자가 사전순으로 정렬된 C자리 문자열.
    string search_number="";    // L개의 0과 C-L개의 1로 구성된 문자열. 겉보기는 C자리 2진수이며 next_permutation() 적용시 더 큰 값으로 증가한다.
    
    input(L,C,word_text,search_number);
    
    do{
        string result=output(word_text,search_number);
        if (keyword_checker(result)){
            cout << result << '\n';
        }
    }while(next_permutation(search_number.begin(),search_number.end()));
    
    return 0;
}