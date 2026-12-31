#include <vector>
using namespace std;

/*
핵심로직: DFS백트래킹 이용하여 라이언이 점수를 가져갈 수 있는 경우의 수를 탐색하며, 남은 화살은 0점에 몰아넣기
            이후 점수 차이를 계산하여 최대 점수차를 갱신하며, 같으면 낮은 점수를 더 많이 맞힌 쪽이 라이언이면 갱신
사용근거: DFS백트래킹을 이용하여 라이언이 점수를 가져갈 수 있는 경우의 수를 탐색하며, 남은 화살은 0점에 몰아넣기
시간복잡도: O(N^2)
*/
vector<int> apeach;
vector<int> ryan(11, 0);
vector<int> best;
int bestDiff = 0;

// 낮은 점수를 더 많이 맞힌 쪽이 a면 true
bool lowerFirst(const vector<int>& a, const vector<int>& b) {
    for (int i = 10; i >= 0; --i)
        if (a[i] != b[i]) return a[i] > b[i];
    return false;
}

void evaluate(int remain) {
    ryan[10] += remain;              // 남은 화살은 0점에 몰아넣기

    int diff = 0;                    // 라이언 - 어피치
    for (int i = 0; i <= 10; ++i) {
        int score = 10 - i;
        if (ryan[i] > apeach[i]) diff += score;
        else if (apeach[i] > 0) diff -= score;
    }

    if (diff > 0 && (diff > bestDiff || (diff == bestDiff && lowerFirst(ryan, best)))) {
        bestDiff = diff;
        best = ryan;
    }

    ryan[10] -= remain;              // 원상복구
}

void dfs(int idx, int remain) {
    if (idx == 11) {
        evaluate(remain);
        return;
    }

    // 1) 이 점수를 가져가기 : 어피치보다 딱 1발 더
    int need = apeach[idx] + 1;
    if (need <= remain) {
        ryan[idx] = need;
        dfs(idx + 1, remain - need);
        ryan[idx] = 0;
    }

    // 2) 이 점수는 포기하기
    dfs(idx + 1, remain);
}

vector<int> solution(int n, vector<int> info) {
    apeach = info;
    ryan.assign(11, 0);
    best = {-1};
    bestDiff = 0;

    dfs(0, n);
    return best;
}