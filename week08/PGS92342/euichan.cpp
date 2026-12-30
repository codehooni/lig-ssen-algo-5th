#include <string>
#include <vector>
#include <cmath>

using namespace std;
/*
 1. 핵심 로직 : DFS로 어피치의 점수와 라이언의 점수를 비교하는데, 백트래킹으로 불필요한 케이스들을 가지치기한다.
 2. 선택 근거
    1) 알고리즘
        a. 10점 ~ 0점 구조를 깊이로 생각하면 좋을 것 같다는 판단 (Dfs)
        b. 남은 화살의 개수를 분배하는 과정이 할당했다 취소하는 과정의 반복일 것이라고 판단 (백트래킹) 
    2) 자료구조
        a. vector -> info가 vector로 주어졌으므로 라이언의 점수, 결과도 동일한 구조이므로 자료형을 통일하는 것이 낫겠다고 판단
 3. 시간 복잡도 : O(11 * 2 ^ 10)
*/

/*
1. 라이언 저번 양궁 대회 우승자, 결승전 진출
2. 어피치랑 맞짱
3. 다양한 선수들이 우승하는 것이 좋음
4. 전 우승자에게 불리
5. 도전자가 n발을 다 쏜 후에 전 우승자가 n발
6. 점수를 계산
    1) 10 ~ 0점
    2) k점을 도전자가 a발 맞췄고, 전 우승자가 b발 -> 더 많이 화살을 맞힌 선수가 k점
    3) 모든 과녁 점수에 대해서 수행
7. 최종 점수가 같으면 도전자가 우승자

이미 n발을 다 쏘고 라이언
가장 큰 점수 차이로 이기기 위해서는 n발의 화살을 어떤 과녁의 점수에 맞춰야 하는지
-> 그리디로 안 됨. 다 해봐야 함.

어피치가 맞춘 수보다 작거나 1큰 경우까지만 보면 됨.
가장 낮은 점수를 더 많이 맞춘 경우!
*/

void Dfs(const vector<int> &info, vector<int> &temp, vector<int> &ans, int depth, int remain, int &maxVal)
{
    if (depth == 10 || !remain)
    {
        temp[10] = remain;
        
        int l = 0;
        int a = 0;
        
        for (int i = 0; i <= 9; i++)
        {
            if (info[i] >= temp[i] && info[i]) a += (10 - i);
            else if (info[i] < temp[i] && temp[i]) l += (10 - i);
        }
        
        int diff = l - a;

        if (diff <= 0) return;
        
        if (maxVal < l - a)
        {
            maxVal = l - a;
            ans = temp;
        }
        else if (maxVal == l - a)
        {
            for (int i = 10; i >= 0; --i)
            {
                /*
                아래의 조건을 제대로 반영을 못 했었음.
                라이언이 가장 큰 점수 차이로 우승할 수 있는 방법이 여러 가지 일 경우,
                가장 낮은 점수를 더 많이 맞힌 경우를 return 해주세요.
                가장 낮은 점수를 맞힌 개수가 같을 경우 계속해서
                그다음으로 낮은 점수를 더 많이 맞힌 경우를 return 해주세요.
                */
                if (temp[i] < ans[i]) return;
                if (temp[i] > ans[i]) break;  // 추가 <- 이걸 안 추가해서 틀렸었음
            }
            ans = temp; // 추가 <- 이걸 안 추가해서 틀렸었음
        }
        
        return;
    }
    
    // 0점으로 지거나 1점 차이로 이기는 경우가 가성비가 좋으므로
    for (int score : {0, info[depth] + 1})
    {
        if (remain - score >= 0)
        {
            remain -= score;
            temp[depth] += score;
            Dfs(info, temp, ans, depth + 1, remain, maxVal);
            remain += score;
            temp[depth] -= score;
        }
    }
}

vector<int> solution(int n, vector<int> info) {
    vector<int> answer(11, 0);
    vector<int> temp(11, 0);
    vector<int> b(1, -1);
    int maxVal = 0;

    Dfs(info, temp, answer, 0, n, maxVal);
    
    if (!maxVal) return b;
    
    for (int i = 0; i <= 10; ++i)
    {
        if (answer[i]) return answer;
    }
    
    return b;
}