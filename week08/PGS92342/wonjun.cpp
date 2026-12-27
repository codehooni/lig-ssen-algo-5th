#include <string>
#include <vector>

using namespace std;

/*
어피치 n발 -> 라이언 n발
과녁: 1~9, 과녁밖 = 0
과녁 안 k=1~9에 대해서
k점에 맞힌 개수가 많은 쪽이 k점 획득 (같으면 어피치, 둘 다 0이면 0)

라이언의 점수가 가장 크게 되는 vector<int> 배치 (0~10)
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

        if (i == 10) {
            int temp = arrow;
            curSol[i] = temp;
            arrow = 0;
            setSol(i + 1, info);
            arrow = temp;
            curSol[i] = 0;
            return;
        }

        int need = info[i] + 1;
        if (arrow >= need) {
            curSol[i] = need;
            arrow -= need;
            setSol(i + 1, info);
            arrow += need;
            curSol[i] = 0;
        }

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