#include <string>
#include <vector>
#include <stack>
#include <cctype>
#include <utility>

// 풀이 알고리즘: Stack
// 시간 복잡도: O(N)
// * 풀이 로직
//  *   1) '['를 만나면, 그 앞에 반드시 오는 반복 횟수(num)와
//  *      그 앞에 있을 수도 있는 문자열(cur)을 같은 레벨로 각 스택에 쌓는다.
//  *        예) "x10[y]z" → 문자열 "x"와 정수 10이 함께 쌓인다.
//  *   2) ']'를 만나면, 괄호 안 문자열(cur)을 정수 스택의 top만큼 반복하고
//  *      문자열 스택의 top(괄호 앞 문자열) 뒤에 붙여 cur를 갱신한다.
//  *   3) 괄호를 완전히 빠져나오면(스택이 비면) cur를 정답에 더한다.
using namespace std;

// 문자열 str을 n번 이어 붙인 문자열을 반환한다. (Python의 str * n)
string RepeatString(const string& str, int n){ 
    if (str.empty()){
        return str;
    }

    string answer="";
    for(int i=0;i<n;i++)
        answer+=str;

    return answer;
}
string solution(string code) {
    // 여기에 코드를 작성하세요.
    stack<int> st_int; // 각 레벨의 반복 횟수
    stack<string> st_string; // 각 레벨의 '[' 앞에 있던 문자열

    string cur; // 현재 레벨에서 만들고 있는 문자열
    int num=0; // 현재 읽고 있는 반복 횟수

    string answer="";
    for (int i=0;i<code.size();i++) {
        if (code[i]=='['){ // Case 1: '['가 나타나는 경우
            st_int.push(num);
            st_string.push(cur);

            num=0;
            cur="";
        }
        else if (code[i]==']') // Case 2: 문자로 ']'가 나타나는 경우
        {
            string tmp = RepeatString(cur,st_int.top());
            st_int.pop();
            
            st_string.top()+=tmp;
            cur = move(st_string.top());

            st_string.pop();

            if (st_int.empty()) // 괄호를 완전히 빠져나옴
            {
                answer+=cur;
                cur="";
            }

        }
        else if (isdigit(code[i])) // Case 3: 숫자가 나타나는 경우
        { 
            num=num*10+code[i]-'0';
        }
        else { // Case 4: 문자가 나타나는 경우
            cur+=code[i];
        }
    }
    answer+=cur; // 마지막 ']' 뒤에 남은 문자
    return answer;
}
