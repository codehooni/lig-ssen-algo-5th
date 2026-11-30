#include <cctype>
#include <stack>
#include <string>
using namespace std;

/*

핵심 로직
문자열을 앞에서부터 훑는다. 영문자를 만나면 함수에서 다음 숫자나 괄호가 나오기 전까지 읽어 result에 붙인다.
숫자는 반복 횟수로 모아 두고, [를 만나면 반복 횟수랑 result에서 괄호 안 내용이 시작되는 위치를 스택에 넣는다.
]를 만나면 가장 최근에 연 괄호의 정보를 꺼내고, 저장한 위치부터의 문자열을 반복한다.
result에 한 번은 이미 들어 있으니까 나머지만 붙인다.

선택 근거
처음에는 문자 덩어리랑 반복 횟수를 큐에 넣어 두고, 나중에 꺼낼 때 횟수만큼 붙이면 될 것 같았다.
그런데 2[a3[b]]를 보면 2를 먼저 읽어도 닫는 괄호가 처음 나왔을 때 써야 하는 횟수는 3이었다.
그래서 문자열을 훑으면서 영문자만 따로 읽는 건 그대로 두고, 괄호 정보는 나중에 넣은 것부터 꺼내도록 했다.

AI 활용
n = n * 10 + (code[i] - '0'); 숫자부분도움바았다
그리고 블럭 구조체 추천을받아 사용하였담
맞다 사실 이문제 나는 진짜 어려웠..
큐로 처리했을 때 괄호 순서가 꼬이는 예를 확인했고, 스택으로 바꾸는 부분과 글 정리에 도움을 받았습니다.

실패 사유
반복 횟수를 큐에 넣어서 먼저 읽은 숫자부터 꺼내다 보니 중첩된 괄호와 반복 횟수가 맞지 않았다.
숫자를 char로 하나씩 저장해서 10 같은 반복 횟수도 하나의 정수로 읽지 못했다.

*/

static void appendText(const string &code, int &i, string &result)
{
    int start = i;
    int length = (int)code.size();
    while (i < length && isalpha(code[i]))
    {
        ++i;
    }
    result.append(code, start, i - start);
}

string solution(string code)
{
    struct Block
    {
        int start;
        int repeat;
    };

    stack<Block> st;
    string result;
    int n = 0;
    int length = (int)code.size();

    for (int i = 0; i < length;)
    {
        if (code[i] >= '0' && code[i] <= '9')
        {
            n = n * 10 + (code[i] - '0');
            ++i;
            continue;
        }
        if (code[i] == '[')
        {
            st.push({(int)result.size(), n});
            n = 0;
            ++i;
            continue;
        }
        if (code[i] == ']')
        {
            Block block = st.top();
            st.pop();
            if (block.repeat > 1)
            {
                string str = result.substr(block.start);
                for (int j = 1; j < block.repeat; ++j)
                {
                    result += str;
                }
            }
            ++i;
            continue;
        }
        appendText(code, i, result);
    }
    return result;
}
