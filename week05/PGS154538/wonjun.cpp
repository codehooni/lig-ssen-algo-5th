#include <string>
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

/*
처음에는 x*3, x*2, x+n으로 했으나 시간초과가 떠서 y/3, y/2, y-n으로 변경하였다.
또한 x=1, y= 2^10 * 3^10과 같이 도달하는 경우의 수가 엄청 많은 경우, 하나의 경우만 확인하도록 visited 생성
*/
int minT = 1000001;   // 최소 변환 횟수
bool isXtoY = false;  // X의 Y 변환 가능여부 확인
vector<int> visited(1000001, 1000001);    // 숫자 방문 여부

void XtoY(int x, int y, int n, int cnt) {
    // 이전에 더 빠르거나 같은 방법으로 도달시 skip
    if (visited[y] <= cnt) return;
    visited[y] = cnt;
    if (x > y/2 && (y-x) % n != 0) return;
    if (x == y) {
        minT = min(minT, cnt);
        isXtoY = true;
        return;
    }
    if (cnt < minT) {
        if (x <= y / 3 && y%3 == 0)    XtoY(x, y/3, n, cnt+1);
        if (x <= y / 2 && ~y&1)        XtoY(x, y/2, n, cnt+1);
        if (x <= y - n)                XtoY(x, y-n, n, cnt+1);
    }
}

int solution(int x, int y, int n) {
    int answer = 0;
    if (x > y/2 && (y-x) % n != 0) return -1;
    
    XtoY(x,y,n,0);
    return (isXtoY) ? minT : -1;
}