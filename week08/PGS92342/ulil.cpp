#include <string>
#include <vector>
using namespace std;
//1. 핵심 로직: 과녁 11칸(인덱스 0이 10점, 10이 0점)마다 라이언이 "이 점수를 가져오기"와 "포기하기" 중 하나를 고르는 모든 경우를 dfs로 만든다.
//              가져오기는 어피치보다 딱 1발 많은 apeach[idx] + 1발을 쏘고, 포기하기는 0발을 쏜다. 화살이 부족하면 가져오기는 하지 않는다.
//              11칸을 다 정하면(idx == 11) 남은 화살을 모두 0점 칸에 넣고, 칸마다 더 많이 맞힌 쪽이 10 - i점을 가져가게 해서 점수를 계산한다.
//              (같으면 어피치가 가져가고, 둘 다 0발이면 아무도 가져가지 않는다.)
//              라이언이 이겼을 때만, 점수 차가 지금까지의 최댓값보다 크거나, 같으면서 낮은 점수를 더 많이 맞혔으면 best에 저장한다.
//              계산이 끝나면 0점에 넣은 화살과 각 칸에 쏜 화살을 되돌려서 다른 경우를 시도한다. 한 번도 이기지 못하면 best는 처음 값 [-1]이 그대로 답이 된다.
//2. 선택 근거: 점수를 가져올 때 어피치보다 2발 이상 더 쏘거나, 포기할 때 1발이라도 쏘는 것은 점수에 도움이 안 되는 화살 낭비다.
//              그래서 칸마다 선택지가 두 개뿐이고, 전체 경우는 2^11 = 2,048가지라 모두 해 봐도 충분히 빠르다.
//              화살은 n발을 모두 써야 하는데, 남은 화살을 0점에 쏘면 점수에 영향이 없고, 낮은 점수를 많이 맞힌 쪽을 고르는 규칙에도 유리하다.
//              점수 차가 같을 때는 isBetter에서 0점(인덱스 10)부터 거꾸로 화살 개수를 비교해, 처음으로 다른 칸에서 더 많이 맞힌 쪽을 답으로 골랐다.
//              lion 배열 하나를 모든 경우가 같이 쓰기 때문에, 돌아올 때 쏜 화살을 꼭 되돌려야 다음 경우의 계산이 섞이지 않는다.
//3. 시간 복잡도: O(2^11 * 11) (점수 11칸마다 두 가지를 고르고, 경우마다 11칸의 점수를 계산)

vector<int> apeach;           // 어피치가 맞힌 화살
vector<int> lion(11, 0);      // 지금 만들고 있는 라이언 화살
vector<int> best = {-1};      // 지금까지 가장 좋은 라이언 화살
int maxDiff = 0;              // 지금까지 가장 큰 점수 차

// 지금 lion이 best보다 낮은 점수를 더 많이 맞혔나
bool isBetter(){
    for(int i = 10; i >= 0; i--){          // 0점(10번)부터 거꾸로 비교
        if(lion[i] != best[i]) return lion[i] > best[i];
    }
    return false;
}

void dfs(int idx, int arrows){             // idx번 점수를 정할 차례, 남은 화살 arrows
    if(idx == 11){                         // 11칸 다 정했으면
        lion[10] += arrows;                // 남은 화살은 0점에

        int ls = 0, as = 0;                // 라이언 점수, 어피치 점수
        for(int i = 0; i < 11; i++){
            if(lion[i] == 0 && apeach[i] == 0) continue;   // 둘 다 0발이면 아무도 못 가짐
            if(lion[i] > apeach[i]) ls += 10 - i;          // 라이언이 더 많으면 라이언
            else as += 10 - i;                             // 같거나 적으면 어피치
        }

        int diff = ls - as;
        if(diff > 0){                                      // 라이언이 이겼을 때만
            if(diff > maxDiff || (diff == maxDiff && isBetter())){
                maxDiff = diff;
                best = lion;
            }
        }
        lion[10] -= arrows;                // 되돌리기
        return;
    }

    int need = apeach[idx] + 1;            // 이 점수를 가져오려면 필요한 화살
    if(arrows >= need){                    // 1. 가져오기
        lion[idx] = need;
        dfs(idx + 1, arrows - need);
        lion[idx] = 0;                     // 되돌리기
    }
    dfs(idx + 1, arrows);                  // 2. 포기하기
}

vector<int> solution(int n, vector<int> info) {
    apeach = info;
    dfs(0, n);
    return best;
}
