/*

0. 선택근거
- 정렬 기준이 2개(HEAD → NUMBER) → 비교 함수를 직접 작성
- 둘 다 같으면 입력 순서 유지 → stable_sort

[AI 사용]
- 직접: HEAD / NUMBER 분리, 비교 함수 구조
- AI: getLen 무한 루프 원인, sort → stable_sort, 숫자로 끝나는 파일명 처리,
  NUMBER 최대 5글자 제한 (수정 코드 제공받음)

1. 아이디어
- 첫 숫자 위치(f)와 숫자 길이(최대 5)를 구해 HEAD, NUMBER를 나눈다.
- HEAD: 소문자로 바꿔 사전순 비교
- NUMBER: 정수로 바꿔 비교 (앞의 0 무시)
- TAIL: 비교하지 않음

2. 시간복잡도
- O(N log N * L); N ≤ 1,000 (파일 수), L ≤ 100 (파일명 길이)
    - 약 100만

3. 자료구조
- files: vector<string>

*/

#include <string>
#include <vector>
#include <utility>
#include <algorithm>
#include <iostream>

using namespace std;

pair<int, int> getDigitRange(const string& s) {
    int f = 0, e = s.size();
    for(int i = 0; i < s.size(); i++) if(isdigit(s[i])) { f = i; break; }
    for(int i = f + 1; i < s.size(); i++) if(!isdigit(s[i])) { e = i; break; }
    return {f, min(e - f, 5)};
}

bool cmp(const string& s1, const string& s2) {
    // 1 단계
    auto [s1I, s1S] = getDigitRange(s1);
    auto [s2I, s2S] = getDigitRange(s2);
    string s1Head = s1.substr(0, s1I);
    string s2Head = s2.substr(0, s2I);
    transform(s1Head.begin(), s1Head.end(), s1Head.begin(), ::tolower);
    transform(s2Head.begin(), s2Head.end(), s2Head.begin(), ::tolower);
    if(s1Head != s2Head) return s1Head < s2Head;
    
    // 2 단계
    return stoi(s1.substr(s1I, s1S)) < stoi(s2.substr(s2I, s2S));
}

vector<string> solution(vector<string> files) {
    stable_sort(files.begin(), files.end(), cmp);
    return files;
}