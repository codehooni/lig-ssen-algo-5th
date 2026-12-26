#include <string>
#include <vector>
#include <cmath>

using namespace std;

/*
    시간 복잡도: O(2^N) (N은 최대 10)
    접근 방식 및 선택 근거:
        1. N의 범위가 작기 때문에 모든 점수 조합을 구해 비교하고, 불가능한 경우 백트래킹으로 가지치기하면 되겠다고 판단함
        2. 우승 방법이 여럿인 경우 가장 낮은 점수를 더 많이 맞혀야하므로 하위 점수를 먼저 맞히는 조합부터 검사함
    핵심 로직:
        1. 하위 점수부터 맞힌 경우와 못맞힌 경우를 나누어 dfs를 진행
        2. 화살을 10발 모두 쏜 경우 현재 점수차를 구하고 점수차가 이전보다 크면 최댓값과 점수 조합 갱신
        3. 점수차가 0이 아닌 경우에만 점수 조합을 반환하고 나머지는 {-1} 반환
*/

int maxDiff;
vector<int> ans(11, 0);

void calcDiff(vector<int> &L, vector<int> &A) {
    int sL = 0, sA = 0;
    
    for (int i = 0; i <= 10; i++) {
        if (L[i] > A[i]) sL += 10 - i;
        else if (A[i] != 0) sA += 10 - i;
    }
    
    int diff = sL - sA;
    if (maxDiff < diff) {
        maxDiff = diff;
        ans = L;
    }
}

void dfs(int start, int cnt, vector<int> &L, vector<int> &A) {
    if (start > 10) return;
    if (cnt == 0) {
        calcDiff(L, A);
        return;
    }

    L[10 - start] += 1;
    dfs(start, cnt - 1, L, A);
    L[10 - start] -= 1;
    dfs(start + 1, cnt, L, A);
}

vector<int> solution(int n, vector<int> info) {
    vector<int> L(11, 0);
    dfs(0, n, L, info);
    return maxDiff == 0 ? (vector<int>){-1} : ans;
}