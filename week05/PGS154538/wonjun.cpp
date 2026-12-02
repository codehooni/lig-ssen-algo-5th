#include <string>
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

/*
x->y 연산
x *=2, x*=3, x += n
셋 중 하나를 사용하여 최소 연산횟수로 y 만들기
y = ax + bn 형식으로 표현된다. 이때 a, b는 2와 3의 배수로만 이루어져있다.
y=49, x=10, n=3 -> 49 = 4*10 +3 +3 +3

minT의 최대값: (y-x) / n
*/
int minT = 1000001;   // 최소 변환 횟수
bool isXtoY = false;  // X의 Y 변환 가능여부 확인
vector<int> visited(1000001, 1000001);    // 숫자 방문 여부

void XtoY(int x, int y, int n, int cnt) {
    if (visited[y] <= cnt) return;
    visited[y] = cnt;
    //cout << x << ", cnt = " << cnt << endl;
    if (x > y/2 && (y-x) % n != 0) return;
    if (x == y) {
        //cout << "x is y, cnt = " << cnt << ", isXtoY = " << isXtoY << endl;
        minT = min(minT, cnt);
        isXtoY = true;
        return;
    }
    if (cnt < minT) {
        if (x <= y / 3 && y%3 == 0)    XtoY(x, y/3, n, cnt+1);
        if (x <= y / 2 &&  ~y&1)       XtoY(x, y/2, n, cnt+1);
        if (x <= y - n)                XtoY(x, y-n, n, cnt+1);
    }
}

int solution(int x, int y, int n) {
    int answer = 0;
    if (x > y/2 && (y-x) % n != 0) return -1;
    minT = (y-x) / n;
    
    XtoY(x,y,n,0);
    return (isXtoY) ? minT : -1;
}