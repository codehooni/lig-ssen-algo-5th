// BOJ 9935 문자열 폭발

// 1. 핵심 로직: 빈 문자열에 한 문자씩 쌓으면서 끝의 문자열이 폭발 문자열과 같은지 비교
// 2. 선정 이유: 의진님 코드를 보고 배웠습니다..
// 3. 시간 복잡도: O(N*M)
#include <iostream>
#include <string>

using namespace std;

string input;
string boom;
string answer="";
int answer_len = 0;
int boom_len;

void Init()
{
    cin >> input >> boom;
    boom_len = boom.size();
}

bool IsBoom()
{
    return boom_len <= answer_len && answer.substr(answer_len - boom_len, boom_len) == boom;
}

int main()
{
    Init();
    
    for(char c : input)
    {
        answer += c;
        answer_len++;
        
        if (IsBoom())
        {
            answer = answer.erase(answer_len - boom_len, boom_len);
            answer_len -= boom_len;
        }
    }
    
    if (answer.empty()) cout << "FRULA";
    else cout << answer;
    
    return 0;
}