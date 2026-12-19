/*

0. 선택근거
- 정렬 후 조합을 이용하면 순서대로 조합이 된다.

1. 아이디어
- 조합으로 푼다.
- 각 조합마다 알파벳 구성이 올바르면 출력한다.

2. 시간복잡도
- O(nCr x n); n ≤ 15, r ≤ 15
    - 최대: 96525

3. 자료구조
- v: vector<char>(n)
- mask: vector<int>(n) // 1의 갯수 = r

*/

#include <iostream>
#include <string>
#include <algorithm>
#include <vector>

using namespace std;

bool isRight(const string& s) {

    int con = 0, vow = 0; 
    for(char c: s) {
        if(c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') vow++;
        else con++;
    }

    return con >= 2 && vow >= 1;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int r, n; cin >> r >> n;

    vector<char> v(n);
    for(char& e : v) cin >> e;
    sort(v.begin(), v.end());
// #define DEBUG
#ifdef DEBUG
    for(char& e : v) cerr << e << ' ';
    cerr << '\n';
#endif

    vector<int> mask(n, 0);
    fill(mask.begin(), mask.begin() + r, 1);
    do {
        string s = "";
        for(int i = 0; i < n; i++)
            if(mask[i]) s += v[i];
        if(isRight(s)) cout << s << '\n';
    } while(prev_permutation(mask.begin(), mask.end()));

    return 0;
}
