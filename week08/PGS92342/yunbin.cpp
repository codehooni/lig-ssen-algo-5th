
#include <string>
#include <vector>
#include <iostream>
using namespace std;

vector<int> apeach(11);
vector<int> lion(11);
vector<int> answer;

int maxScore = 0;
bool found = false;

void dfs(int index, int remain) {

    // 모든 점수 구간 탐색 완료
    if(index == 11) {

        // 남은 화살은 0점 구간에 전부 배치
        lion[10] += remain;

        int lionScore = 0;
        int apeachScore = 0;

        // 점수 계산
        for(int i = 0; i < 11; i++) {

            if(lion[i] == 0 && apeach[i] == 0)
                continue;

            if(lion[i] > apeach[i]) {
                lionScore += 10 - i;
            }
            else {
                apeachScore += 10 - i;
            }
        }

        int diff = lionScore - apeachScore;

        // 최대 점수 차이 갱신
        if(diff > maxScore) {
            maxScore = diff;
            answer = lion;
            found = true;
        }

        // 점수 차이가 같으면 낮은 점수 구간부터 비교
        else if(diff == maxScore && found) {

            for(int i = 10; i >= 0; i--) {

                if(lion[i] == answer[i])
                    continue;

                if(lion[i] > answer[i]) {
                    answer = lion;
                }

                break;
            }
        }

        // 상태 복구
        lion[10] -= remain;

        return;
    }

    // 1. 현재 점수 구간 포기
    dfs(index + 1, remain);

    // 2. 현재 점수 구간 획득
    int need = apeach[index] + 1;

    if(remain >= need) {

        lion[index] = need;

        dfs(index + 1, remain - need);

        // 백트래킹
        lion[index] = 0;
    }
}

vector<int> solution(int n, vector<int> info) {

    apeach = info;

    lion.assign(11, 0);
    answer.clear();

    maxScore = 0;
    found = false;

    dfs(0, n);

    if(!found)
        return {-1};

    return answer;
}
