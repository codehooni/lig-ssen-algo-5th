#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/*
 1. 핵심 로직 : 정렬 후 mask 배열을 이용해 next_permutation을 순회하며, 모음 1개 이상, 자음 2개 이상에 해당하는 경우만 출력한다.
 2. 선택 근거
    1) 알고리즘
        a. 알파벳이 정렬되어 있다는 정보를 보고 순열이 아닌 조합으로 풀어야 함을 파악했다.
    2) 자료구조
        a. 정수 배열 : vector -> 입력 받은 개수만큼만 정렬을 하고, permutation을 구해야 하므로 vector로 가변 배열을 생성했다.
 3. 시간 복잡도 : O(_CC_L \cdot C)
*/

/*
1. 최백준 방 열쇠를 주머니에 넣은 채 깜빡하고 서울 감 -> 다른 조교들 당황
2. 702호에 새로운 보안 시스템 설치 -> 암호
3. 서로 '다른' L개의 알파벳 '소문자'
4. 최소 한 개의 모음 'aeiou'
5. 최소 두 개의 자음
6. 알파벳은 정렬되어 있음 (오름차순)
-> 조합

암호 추측
C개의 문자들이 모두 주어졌을 때, 가능성 있는 모든 암호 구하기
*/

// vowel consonant

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("test.txt", "r", stdin);

    int L, C;
    cin >> L >> C;

    vector<char> v(C, 0);

    for (int i = 0; i < C; ++i)
    {
        cin >> v[i];
    }

    sort(v.begin(), v.end());

    vector<int> mask(v.size(), 1);
    for (int i = 0; i < L; ++i) mask[i] = 0;

    do
    {
        string str;
        int vowel = 0;
        int consonant = 0;

        for (int i = 0; i < v.size(); ++i)
        {
            if (mask[i] == 0)
            {
                if (v[i] == 'a' || v[i] == 'e' || v[i] == 'i' || v[i] == 'o' ||v[i] == 'u') ++vowel;
                else ++consonant;

                str += v[i];
            }
        }

        if (vowel >= 1 && consonant >= 2) cout << str << '\n';
    }
    while(next_permutation(mask.begin(), mask.end()));

    return 0;
}