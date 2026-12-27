#include <vector>
#include <algorithm>

using namespace std;

vector<int> selected(11, 0);
vector<int> answer(11, 0);
int max_diff;

/*
1 <= n <= 10

문제 조건:
1. 특정 점수에서 라이언이 어피치보다 화살을 많이 맞히면
   라이언이 해당 점수를 가져간다.

2. 화살 개수가 같으면 어피치가 점수를 가져간다.
   단, 둘 다 0발이면 아무도 점수를 얻지 못한다.

3. 가장 큰 점수 차이로 라이언이 승리하는 경우를 구한다.

4. 점수 차이가 같다면 낮은 점수에 더 많은 화살을
   맞힌 경우를 우선한다.

핵심 로직: DFS(백트래킹) + 완전탐색

*/

void calculate(const vector<int>& info) {
    int ryan = 0;
    int apeach = 0;

    for (int i = 0; i < 11; i++) {
        int score = 10 - i;

        if (selected[i] > info[i]) {
            ryan += score;
        }
        else if (info[i] > 0) {
            apeach += score;
        }
    }

    int diff = ryan - apeach;

    if (diff <= 0) return;

    if (diff > max_diff) {
        max_diff = diff;
        answer = selected;
    }
    else if (diff == max_diff) {
        for (int i = 10; i >= 0; i--) {
            if (selected[i] == answer[i]) continue;

            if (selected[i] > answer[i]) {
                answer = selected;
            }

            break;
        }
    }
}

void process(int idx, int remain, const vector<int>& info) {
    if (idx == 10) {
        selected[10] = remain;
        calculate(info);
        selected[10] = 0;
        return;
    }

    int need = info[idx] + 1;

    if (remain >= need) {
        selected[idx] = need;

        process(idx + 1, remain - need, info);

        selected[idx] = 0;
    }

    process(idx + 1, remain, info);
}

vector<int> solution(int n, vector<int> info) {
    selected.assign(11, 0);
    answer.assign(11, 0);
    max_diff = 0;

    process(0, n, info);

    if (max_diff == 0) {
        return {-1};
    }

    return answer;
}