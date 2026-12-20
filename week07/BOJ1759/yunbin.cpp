#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

/*

핵심 로직
전체 문자 m개 중 암호의 길이인 n개만 골라야 해서 mask에 0을 n개 넣어둔다.
next_permutation을 돌리면서 0인 위치의 문자를 붙이고 모음이랑 자음의 개수를 센다.
모음이 1개 이상이고 자음이 2개 이상이면 해당 암호를 출력한다.

선택 근거
암호의 문자는 오름차순으로 나와야 하니 문자를 미리 한 번 정렬하면 되겠다 싶었다.
문자의 순서까지 다 바꿔볼 필요가 없어 조합을 사용했다.
mask가 0011이라면 앞의 두 문자부터 고르게 된다. 0의 위치만 바꾸면 사전순으로 조합을 구할 수 있다.

시간 복잡도
m개 중 n개를 뽑는 조합의 수를 K라고 하면 mask를 검사하는 데 O(K * m)이 걸린다.
처음 정렬까지 포함하면 O(m log m + K * m)이다.

AI 활용
빠져 있던 문자 입력과 정렬 부분, 글 정리에 도움을 받았다.

*/

bool check(char c)
{
    if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u')
        return true;
    return false;
}

int main(void)
{
    int n, m;
    cin >> n;
    cin >> m;
    vector<char> arr(m);
    for (int i = 0; i < m; i++)
    {
        cin >> arr[i];
    }
    sort(arr.begin(), arr.end());
    vector<int> mask(m, 1);
    for (int i = 0; i < n; i++)
        mask[i] = 0;
    do
    {
        string s = "";
        int n1 = 0, n2 = 0;
        for (int i = 0; i < m; i++)
        {
            if (mask[i] != 0)
                continue;
            if (check(arr[i]))
                n1++;
            else
            {
                n2++;
            }
            s += arr[i];
        }
        if (n1 >= 1 && n2 >= 2)
            cout << s << endl;

    } while (next_permutation(mask.begin(), mask.end()));
}
