#include <string>
#include <vector>

using namespace std;

/*
1) 핵심 로직: k(1~10)점 칸에서 [어피치+1]을 쏘고 k점 획득 또는 아무것도 쏘지 않고 0점 (다음칸에 투자) 둘 중 하나만 선택
            남은 화살은 전부 0점 칸으로 보내기
2) 선택 근거: 각 칸에서 획득할 수 있는 점수는 k점 또는 0점이므로 마지막에 한 번에 검사해야한다.
*/

class lion {
private:
    int arrow;  // 남은 화살
    vector<int> curSol; // 맞힌 화살 목록
    int maxDiff;
    vector<int> maxSol;
    
    int cmp (const vector<int>& inf) {
        int ryan = 0;
        int apeach = 0;
        for (int i = 0; i < 11; i++) {
            if (inf[i] == 0 && curSol[i] == 0) continue;
            if (inf[i] < curSol[i]) ryan += (10-i);
            else apeach += (10-i);
        }
        return (ryan - apeach);
    }
    // sol과 maxSol을 비교하여, 더 높은 점수칸에 많이 맞혔다면 true 반환 (같은 점수일때 갱신여부)
    bool isBetter(const vector<int> & sol) {
        if (maxSol.empty()) return true;
        for (int i = 10; i >=0; i--) if (sol[i] != maxSol[i]) return sol[i] > maxSol[i];
        return false;
    }
public:
    lion(int n) : arrow(n), curSol(11,0), maxDiff(0) {}
    
    // arrow = 0일때까지 탐색
    void setSol(int i, const vector<int>& info) {
        // 0점까지 탐색이 종료되었다면 최대값인지 확인
        if (i == 11) {
            if (arrow != 0) return;
            int curDiff = cmp(info);
            if (curDiff > 0) {
                if (curDiff > maxDiff || (curDiff == maxDiff && isBetter(curSol))) {
                    maxDiff = curDiff;
                    maxSol = curSol;
                }
            }
            return;
        }
        // 0점에는 남은 화살을 모두 사용해야 함
        if (i == 10) {
            int temp = arrow;
            curSol[i] = temp;
            arrow = 0;
            setSol(i + 1, info);
            arrow = temp;
            curSol[i] = 0;
            return;
        }
        // 1) apeach보다 한 개만 더 쏴서 점수 획득하기
        int need = info[i] + 1;
        if (arrow >= need) {
            curSol[i] = need;
            arrow -= need;
            setSol(i + 1, info);
            arrow += need;
            curSol[i] = 0;
        }
        // 2) 해당 점수칸은 맞히지 않고 넘어기가
        setSol(i + 1, info);
    }
    vector<int> getAnswer() const {
        if (maxDiff <= 0 || maxSol.empty()) return {-1};
        return maxSol;
    }
};

vector<int> solution(int n, vector<int> info) {
    lion l(n);
    l.setSol(0, info);
    return l.getAnswer();
}
