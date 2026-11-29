#include <iostream>
#include <string>
#include <vector>
#include <stack>
using namespace std;

/*
1. 핵심 로직: 재귀 함수를 호출에 괄호 안의 괄호를 처리한다.

2. 선택 근거: 괄호 안에 괄호가 부분의 요소가 반복되는 것으로 보여 재귀로 접근했다.

3. 틀린 이유: 엣지 케이스 탐색을 충분히 못 했다.
   - 이전 코드는 괄호 하나를 풀고 나서 반복 횟수 cnt를 0으로 초기화하지 않았다.
   - 그래서 한 문자열 안에 x[A]가 연달아 나오면 앞 숫자가 cnt에 그대로 남아 다음 숫자 뒤에 이어 붙었다.
     예) "2[a]3[b]" -> 정답 "aabbb"
         이전 코드: 2[a] 처리 후 cnt = 2 그대로 -> '3'을 읽으면 cnt = 2 * 10 + 3 = 23
                    -> "aa" + "b" x 23 으로 오답
   - 같은 단계에 괄호가 많을수록 cnt가 2 -> 23 -> 234 -> ... 로 계속 커진다.
     그러면 문자열이 지나치게 길어져 시간/메모리 초과가 나거나, int 오버플로가 생긴다.
   - 괄호 안쪽은 재귀 호출에서 cnt가 새로 0부터 시작한다.
     그래서 "3[a2[c]]"처럼 단계마다 괄호가 하나뿐인 예제는 통과했고, 버그를 찾기 어려웠다.
   - 수정: 괄호 하나를 풀어 temp에 붙인 직후 cnt = 0으로 초기화한다.
*/

/*
1. 전술 통신망
2. 대역폭 아끼기 위해 압축
3. 규칙은 다음과 같음
4. x[A]는 A를 x번 반복 1이상의 정수, 두 자리 이상 가능
5. A 안에 다시 y[B] 형태 가능 -> 여러 겹 중첩 가능

재귀
*/

string StrExtend(string &str)
{
    int cnt = 0;

    string temp;
    string temp_sub;

    bool gwalho = false;
    int gwalho_cnt = 0;

    for (int i = 0; i < str.length(); ++i)
    {
        if ('0' <= str[i] && str[i] <= '9')
        {
            if (!gwalho)
            {
                cnt = cnt * 10 + str[i] - '0';
            }
            else
            {
                temp_sub += str[i];
            }            
        }
        else if (str[i] == '[')
        {
            if (gwalho)
            {
                temp_sub += str[i];
                ++gwalho_cnt;
            }
            else
            {
                gwalho = true;
                temp_sub.clear();
            }
        }
        else if (str[i] == ']')
        {
            if (!gwalho_cnt)
            {
                temp_sub = StrExtend(temp_sub);

                for (int j = 0; j < cnt; ++j)
                {
                    temp += temp_sub;
                }

                cnt = 0;
                gwalho = false;
            }
            else
            {
                temp_sub += str[i];
                --gwalho_cnt;
            }
        }
        else
        {
            if (gwalho)
            {
                temp_sub += str[i];
            }
            else
            {
                temp += str[i];
            }
        }
    }

    return temp;
}

string solution(string code)
{
    return StrExtend(code);
}