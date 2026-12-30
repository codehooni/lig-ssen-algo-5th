#include <string>
#include <vector>
#include <iostream>
using namespace std;

/*

핵심 로직
10점부터 해당 점수에 한 발도 안 쏘는 경우랑 어피치보다 한 발 더 쏘는 경우로 나눠서 dfs를 돌린다.
남은 화살은 전부 0점에 넣어주고 라이언이 어피치보다 몇 점 더 얻었는지 계산한다.
점수 차이가 가장 클 때의 배열을 answer에 저장하고 한 번도 이기지 못하면 -1을 담아서 반환한다.

선택 근거
어피치가 10점에 2발을 쐈으면 라이언이 1발이나 2발을 쏴도 어차피 어피치가 10점을 가져간다.
그러면 아예 안 쏘고 다른 곳에 쓰는 게 낫다. 반대로 3발부터는 몇 발을 쏴도 라이언이 얻는 점수는 10점이다.
결국 0발이랑 3발을 쏘는 경우만 확인하면 되는 거였다.

점수 차이가 같을 때는 낮은 점수에 더 많이 맞힌 경우를 골라야 한다.
배열에는 10점부터 들어가 있으니 뒤에서부터 비교하다가 화살 개수가 다르면 거기서 결정하면 된다.
남은 화살을 0점에 다 넣어주는 이유도 점수 차이는 그대로인데 0점부터 비교하기 때문이다.

시간 복잡도
점수 구간이 K개라면 구간마다 두 가지 경우가 있고 마지막에 K개 구간의 점수를 계산해서 O(2^K * K)이다.
이 문제는 구간이 11개라 최대 2048가지 경우를 확인한다.

AI 활용
이 문제는 혼자 못 풀어서 GPT를 참고하면서 주석을 남겼다.

*/

vector<int> apeach(11);
vector<int> lion(11);
vector<int> answer;

int maxScore = 0;
bool found = false;

void dfs(int index, int remain)
{

    if (index == 11)
    {

        lion[10] += remain;

        int lionScore = 0;
        int apeachScore = 0;

        for (int i = 0; i < 11; i++)
        {

            if (lion[i] == 0 && apeach[i] == 0)
                continue;

            if (lion[i] > apeach[i])
            {
                lionScore += 10 - i;
            }
            else
            {
                apeachScore += 10 - i;
            }
        }

        int diff = lionScore - apeachScore;

        if (diff > maxScore)
        {
            maxScore = diff;
            answer = lion;
            found = true;
        }

        else if (diff == maxScore && found)
        {

            for (int i = 10; i >= 0; i--)
            {

                if (lion[i] == answer[i])
                    continue;

                if (lion[i] > answer[i])
                {
                    answer = lion;
                }

                break;
            }
        }

        lion[10] -= remain;

        return;
    }

    // 1. 현재 점수 구간 포기
    dfs(index + 1, remain);

    // 2. 현재 점수 구간 획득
    int need = apeach[index] + 1;

    if (remain >= need)
    {

        lion[index] = need;

        dfs(index + 1, remain - need);

        // 백트래킹
        lion[index] = 0;
    }
}

vector<int> solution(int n, vector<int> info)
{

    apeach = info;

    lion.assign(11, 0);
    answer.clear();

    maxScore = 0;
    found = false;

    dfs(0, n);

    if (!found)
        return {-1};

    return answer;
}
