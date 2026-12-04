#include <string>
#include <vector>
#include <algorithm>
using namespace std;
int Min=10000000;
int target;
int num;
int visited[1000001];
void dfs(int number, int cnt) {
    if (cnt >= Min || number < target) return;
    if (visited[number] <= cnt) return;

    if (number == target) {
        Min = cnt;
        return;
    }

    visited[number] = cnt;
    
    if(number%3 ==0)
        dfs(number / 3, cnt + 1);
    if(number%2 == 0)
        dfs(number / 2, cnt + 1);
    if(number-num >=target)
        dfs(number - num, cnt + 1);
}

int solution(int x, int y, int n) {
    int answer = 0;
    target = x;
    num = n;
    fill(visited, visited + 1000001, 10000000);
    dfs(y,0);
    
    return Min == 10000000 ? -1 : Min;
}