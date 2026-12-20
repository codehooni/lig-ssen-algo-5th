#include <iostream>
#include <string>

using namespace std;

/*
    1. 핵심 로직: 새로운 문자열에 s의 값을 넣고, 매 삽입 이후 해당 문자열의 끝을 검사하여 폭탄을 제거한다.
    2. 선택 근거: 처음에는 substr의 재귀호출을 사용하는 방법을 고려하였으나, FRULA 상황에서 OUT OF RANGE가 발생하여
                  문자열 생성 방식으로 전환하였다.
                  시간복잡도: O(s.size() + b.size())
*/

string s, b, result;

// s에서 b 찾기
bool CheckBomb(void) {
    size_t bs = b.size();
    for (char c : s) {
        result.push_back(c);
        if (result.size() >= bs && result.compare(result.size() - bs, bs, b) == 0) {
            result.erase(result.size() - bs);
        }
    }
    return result.empty();
}

int main()
{
    cin >> s >> b;
    result.reserve(s.size());

    cout << (CheckBomb() ? "FRULA" : result);
    
    return 0;
}
