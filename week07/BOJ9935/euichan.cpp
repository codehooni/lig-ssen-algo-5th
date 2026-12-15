#include <iostream>
#include <cstdint>
#include <string>

using namespace std;

/*
 1. 핵심 로직 : 하나씩 string을 stack처럼 사용해서 문자를 담고, boom과 일치하면 pop_back한다.
 2. 선택 근거
    1) 알고리즘
        a. AI한테 물어보았다.. 이 문제는 시간 복잡도로 인해서 find를 사용할 수 없다.
    2) 자료구조
        a. string을 stack 처럼 활용할 수 있으므로 string을 사용했다.
 3. 시간 복잡도 : O(N * M) (사실상 O(N)에 가까운 선형 시간)
*/

/*
1. 문자열 폭발?
2. 폭발 문자열이 폭발하면 문자는 문자열에서 사라짐
3. 남은 문자열은 합쳐짐
4. 새로 생긴 문자열에 폭발 문자열이 포함되어 있을 수도 있음!!!!!!
5. 폭발은 폭발 문자열이 문자열에 없을 때까지 계속됨

남아있는 문자가 없으면 FRULA를 출력

첫째 줄에 문자열
둘째 줄에 폭발 문자열

폭발 문자열만큼의 윈도우를 만들어서 할까? 비트 연산으로 처리 가능할 것 같은데
-> 너무 복잡해서 파기

그럼 어떻게 해결할 수 있을까?
슬라이딩 윈도우로 비교하는 것이 좋아보이는데, 아니면 그냥 find로 찾아도 되고..
-> AI한테 물어봄.. 문자를 스택처럼..
*/

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    string str, boom_str;
    cin >> str >> boom_str;

    string result = "";
    int boom_len = boom_str.length();

    for (char c : str)
    {
        result.push_back(c); // 1. 문자를 하나씩 스택(result)에 넣음

        // 2. 현재 쌓인 길이가 폭발 문자열보다 길거나 같고, 방금 넣은 글자가 폭발 문자열의 마지막 글자와 같다면 검사
        if (result.length() >= boom_len && result.back() == boom_str.back())
        {
            bool is_boom = true;
            for (int i = 0; i < boom_len; ++i)
            {
                if (result[result.length() - boom_len + i] != boom_str[i])
                {
                    is_boom = false;
                    break;
                }
            }

            // 3. 폭발 문자열과 일치하면 길이만큼 뒤에서 제거
            if (is_boom)
            {
                for (int i = 0; i < boom_len; ++i)
                {
                    result.pop_back();
                }
            }
        }
    }

    if (result.empty()) cout << "FRULA\n";
    else cout << result << '\n';

    return 0;
}