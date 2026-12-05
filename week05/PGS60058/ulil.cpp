#include <bits/stdc++.h>

using namespace std;
//1. 핵심 로직: 문제에 적힌 1~4단계를 그대로 구현하고, "v에 대해 1단계부터 다시 수행"은 solution(v)를 다시 부르는 재귀로 처리한다.
//              p가 비어 있으면 빈 문자열을 반환한다. 재귀는 여기서 멈춘다.
//              '('면 +1, ')'면 -1로 세다가 처음 0이 되는 곳까지를 u, 나머지를 v로 나눈다.
//              u가 올바르면 u 뒤에 solution(v)를 붙여 반환한다.
//              u가 올바르지 않으면 "(" + solution(v) + ")" 뒤에, u의 앞뒤 글자를 빼고 괄호 방향을 바꾼 것을 붙여 반환한다.
//2. 선택 근거: 문제에서 변환 과정을 단계별로 알려 줘서, 순서대로 옮기는 구현으로 풀었다.
//              u는 더 이상 나눌 수 없는 균형잡힌 문자열이어야 해서, 개수가 처음 같아지는 곳에서 break로 바로 멈췄다.
//              u는 이미 균형잡혀 있어 개수가 같으므로, 올바른지 확인할 때는 중간에 cnt가 음수가 되는지만 보면 된다.
//              4-4의 "뒤집기"는 순서를 거꾸로 하는 reverse가 아니라 '('와 ')'를 서로 바꾸는 것이다.
//3. 시간 복잡도: O(N^2) (재귀할 때마다 문자열을 자르고 확인하며, N은 최대 1,000)

// u가 올바른 괄호 문자열인지 확인 
bool isCorrect(string u) {
    int cnt = 0;
    for (char c : u) {
        if (c == '(') cnt++;
        else cnt--;
        if (cnt < 0) return false;
    }
    return true;
}

string solution(string p) {
    // 1. 빈 문자열이면 빈 문자열 반환 (재귀 멈춤)
    if (p.empty()) return "";

    // 2. u, v로 나누기: cnt가 처음 0이 되는 곳까지가 u
    int cnt = 0, idx = 0;
    for (int i = 0; i < (int)p.size(); i++) {
        if (p[i] == '(') cnt++;
        else cnt--;
        if (cnt == 0) {
            idx = i + 1; // u의 길이
            break;
        }
    }
    string u = p.substr(0, idx);
    string v = p.substr(idx);

    // 3. u가 올바르면 u + (v를 다시 변환한 것)
    if (isCorrect(u)) return u + solution(v);

    // 4. u가 올바르지 않으면
    string result = "(" + solution(v) + ")";  // 4-1 ~ 4-3
    for (int i = 1; i < (int)u.size() - 1; i++) { // 4-4 앞뒤 빼고
        if (u[i] == '(') result += ')'; //괄호 방향 바꿔서 붙이기
        else result += '(';
    }
    return result; // 4-5
}
