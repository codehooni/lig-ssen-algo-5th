#include <string>

using namespace std;

/*

핵심 로직
빈 문자열이면 바로 반환한다. 왼쪽부터 괄호 개수를 세다가 여는 괄호랑 닫는 괄호 개수가
처음으로 같아지는 곳까지를 u로 자르고, 나머지는 v로 둔다.
u가 올바르면 뒤에 solution(v)를 붙인다. 중간에 닫는 괄호가 더 많아지는 u라면
solution(v)를 괄호로 감싸고, u의 처음과 끝을 떼고 나머지 괄호를 뒤집어서 뒤에 붙인다.

선택 근거
이 문제는 못풀었다.. 망할 괄호 문제가 왜이렇게 어려운걸까..
근데 사실 거의 다 구현은 했지만 3번 조건에서 틀렸다. 재귀를 사용해야한다는 발상을
solution에서도 할 수 있다는 걸 간과했다. 그래서 함수를 새로 빼는 거에만 생각하다보니 로직이
복잡해지고 결국 실패했다. 그리고 문제에 대한 이해도도 좀 떨어졌던거같다.

다시 보니까 3번에서 u가 올바르면 그대로 붙이면 되고, 그 뒤에 붙일 v에 같은 작업을 한 번 더 하는 거였다.
처음에 받은 p나 잘라낸 v나 결국 괄호 문자열을 넣어서 올바른 괄호 문자열을 돌려받는 건 똑같은데,
이걸 굳이 따로 빼려고 해서 더 복잡하게 생각한 거 같다. 그러면 그냥 solution(v) 부르면 되는 거 아닌가.. 싶었다.
u가 올바르지 않을 때도 v를 처리하는 것까지는 같다. 그 결과를 어디에 붙이고 u를 어떻게 바꾸는지만 달라서
v를 만드는 건 두 경우 다 solution에 맡기고, u를 검사하는 거랑 괄호를 뒤집는 부분은 따로 뒀다.

AI 활용
3번 조건에서 solution(v)로 재귀를 돌리는 부분에 도움을 받았다. 글 정리에도 도움을 받았다.

*/

bool check(string s)
{
    int cnt = 0;

    for (char c : s)
    {
        if (c == '(')
            cnt++;
        else
            cnt--;
        if (cnt < 0)
            return false;
    }

    return cnt == 0;
}

pair<string, string> firstStep(string w)
{
    if (w.empty())
        return {"", ""};

    int cnt = 0;
    string u = "";
    string v = "";

    for (int i = 0; i < w.length(); i++)
    {
        if (w[i] == '(')
            cnt++;
        else
            cnt--;

        if (cnt == 0)
        {
            u = w.substr(0, i + 1);
            v = w.substr(i + 1);
            break;
        }
    }

    return {u, v};
}

string twoStep(string w)
{
    string result = "";

    for (int i = 1; i < w.length() - 1; i++)
    {
        result += w[i] == ')' ? '(' : ')';
    }

    return result;
}

string solution(string p)
{
    if (p.empty())
        return "";

    auto [u, v] = firstStep(p);

    if (check(u))
    {
        return u + solution(v);
    }
    else
    {
        return "(" + solution(v) + ")" + twoStep(u);
    }

    return "";
}
