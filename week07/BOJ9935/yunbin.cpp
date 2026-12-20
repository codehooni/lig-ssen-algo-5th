#include <iostream>
#include <queue>
#include <string>
using namespace std;

/*

핵심 로직
문자열을 큐에 넣고 앞에서부터 하나씩 꺼내 result에 붙인다.
result의 길이가 폭탄 길이 이상이면 뒤쪽에서 폭탄 길이만큼 compare로 비교한다.
일치하면 resize로 그만큼 길이를 줄이고, 최종 result가 비어 있으면 FRULA를 출력한다.

선택 근거
처음에는 find로 폭탄을 찾아서 전부 지워버리려고 했다. 근데 삭제할 때마다 뒤에 남아있는 문자들을
앞으로 당겨야 해서 이 부분에서 시간이 오래 걸릴 수 있겠더군요.
aabb에서 ab를 폭파하면 남은 문자들이 붙으면서 또 ab가 된다.
그래서 문자를 하나씩 붙이고 result의 뒤쪽에서 폭탄이 새로 만들어졌는지만 확인하도록 했다.

시간 복잡도
원본 문자열 길이가 N, 폭탄 길이가 M이면 문자마다 최대 M글자를 비교하므로 O(N * M)이다.

AI 활용
compare, resize로 문자열 뒤쪽을 검사하고 지우는 방법과 입력받는 부분에 도움을 받았다.
글 정리에도 도움을 받았다.

*/

int main(void)
{
    queue<char> que;
    char c;
    string result;
    string boom;
    string input;
    cin >> input >> boom;

    for (char c : input)
    {
        que.push(c);
    }

    while (!que.empty())
    {
        result += que.front();
        que.pop();
        if (result.size() >= boom.size())
        {
            int len = result.size() - boom.size();
            if (result.compare(len, boom.size(), boom) == 0)
                result.resize(len);
        }
    }
    if (result.empty())
    {
        cout << "FRULA";
        return 0;
    }
    cout << result;
    return 0;
}
