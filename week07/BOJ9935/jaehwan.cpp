// BOJ 9935 문자열 폭발

// 1. 핵심 로직: 폭발 문자열의 문자 하나마다 입력 문자열을 순회하며 찾아낸 문자를 삭제
// 2. 선정 이유: 이것 외에 최적화할 방법이 생각이 나지 않음.
// 3. 시간 복잡도: O(N^2)
#include <iostream>
#include <string>

using namespace std;

string input;
string boom;

void Init()
{
    cin >> input >> boom;
}

int main()
{
    Init();
    for(auto iter = boom.begin(); iter != boom.end(); iter++)
    {
        for(int iiter = input.find(*iter); iiter != input.npos; iiter = input.find(*iter))
            input.erase(iiter, 1);
    }
    if(input.empty()) cout << "FRULA";
    else cout << input;
    return 0;
}