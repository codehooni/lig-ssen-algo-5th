#include <iostream>
#include <string>
#include <vector>
#include <stack>
#define MAX_LEN (1000 + 2)

using namespace std;

/*
 1. 핵심 로직 : 문자열을 수정하는 과정을 재귀함수로 구현했다.
 2. 선택 근거
    1) 알고리즘 : 문자열을 u v로 나누고 연쇄적으로 v를 다시 u v로 나누는 구조이므로 자연스럽게 재귀함수를 떠올렸다.
    2) 자료구조 : 이전에 괄호 짝을 맞추는 문제를 풀었던 경험을 기반으로 문자열 나누기, 뒤집기, 올바름 판별에 stack을 사용했다.
 3. 시간 복잡도 : O(N^2) -> 재귀 코드의 복잡도는 (재귀 호출 횟수) X (호출 한 번당 비용)으로 계산하므로.. 불필요한 복사를 없애면 개선 가능할 것으로 보임
*/

/*
1. 괄호의 개수는 맞지만, 짝이 안 맞음
2. 개수가 같다면 -> 균형잡힌 괄호 문자열
3. 괄호의 짝도 모두 맞을 경우 -> 올바른 괄호 문자열

올바른 문자열로 변환하는 과정!
1) 입력 빈 -> 빈 문자열 반환
2) w를 두 균형 -> u, v -> u는 더 이상 분리할 수 없어야 함. v는 빈 문자열 가능
3) u가 올바르다면, v에 대해 1단계부터 (약간 재귀 구조인 것 같은데, 스텍을 써도 될지도)
    3-1) 수행한 결과를 u에 이어 붙인 후 반환
4) u가 올바르지 않다면,
    4-1) 빈 문자열에 첫 번째 문자로 '(' 붙이기
    4-2) v에 대해 1단계부터 재귀적으로 수행한 결과 이어 붙이기
    4-3) ')'를 다시 붙이기
    4-4) u의 첫 번째와 마지막 문자를 제거, 나머지 문자열의 괄호 방향을 뒤집
    4-5) 생성된 문자열을 반환
*/

// 올바른 문자열인지 판단하는 함수
bool IsCorrect(string str)
{
    stack<char> s;
    
    for (auto sstr : str)
    {
        if (sstr == '(')
        {
            s.push('(');
        }
        else
        {
            if (s.empty()) return false;
            s.pop();
        }
    }
    
    if (s.empty()) return true;
    return false;
}

// 문자열을 u와 v로 나누는 함수
pair<string, string> DivideStr(string str)
{
    stack<char> s;
    pair<string, string> ans;
    
    for (int i = 0; i < str.length(); ++i)
    {
        if (str[i] == '(')
        {
            if (!s.empty() && s.top() == ')') s.pop();
            else s.push('(');
        }
        else
        {
            if (!s.empty() && s.top() == '(') s.pop();
            else s.push(')');
        }
        
        if (s.empty())
        {
            ans.first = str.substr(0, i + 1);
            string second;
            if (str.length() > i)
            {
                second = str.substr(i + 1);
                ans.second = second;
            }
            return ans;
        }
    }
    
    return {"", ""};
}

// 괄호를 뒤집는 함수
string FilpStr(string str)
{
    string temp = "";
    for(auto sstr : str)
    {
        if (sstr == '(') temp += ')';
        else temp += '(';
    }
    return temp;
}

// 올바르게 만드는 함수
string StrModifier(string p)
{    
    pair<string, string> uv1 = DivideStr(p);
    string u = uv1.first;
    string v = uv1.second;
    
    if (u == "" && v == "") return ""; // 이게 없어서 Segmentation Fault가 났었음
    
    if (IsCorrect(u))
    {
        string corrected_v = StrModifier(v);
        u += corrected_v;
        return u;
    }
    else
    {
        string temp = "(";
        temp += StrModifier(v);
        temp += ")";
        u = u.substr(1);
        u.pop_back();
        temp += FilpStr(u);
        return temp;
    }
    
    return "";
}

string solution(string p)
{
    if (p.empty()) return p; // 빈 경우 처리
    if (IsCorrect(p)) return p; // 올바른 경우 처리
    
    string answer = StrModifier(p);
    return answer;
}