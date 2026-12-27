/*

0. 선택근거
- n ≤ 10, 점수 칸 11개로 입력이 작아 완전탐색(백트래킹) 선택
- 화살을 쏘는 순서는 상관없고 점수별 개수만 중요 → 중복조합

[AI 사용]
- 직접: 완전탐색 방향, 재귀 뼈대, getScore / cmpScore 분리 (30분 + 힌트 후 20분)
- AI 힌트: 순열이 아닌 중복조합으로 세기(start 인자), return 누락, 둘 다 0발인 경우, 점수 차 기준 비교, 동점 처리
- AI 코드: 정답 코드를 한 번 봄, depth == n 블록의 갱신 로직은 AI 수정안 사용

1. 아이디어
- k(1 ~ 10)점에 대해 점수는 더 많이 맞춘 사람이 가져간다. (동점은 어피치)

- 모든 경우의 수는 10G라 불가
- 중복조합이면 C(20, 10) = 184,756
- n발을 다 쏘면 점수 차(라이언 - 어피치) 계산
  - 0 이하: 무시 (끝까지 없으면 {-1})
  - 최대보다 큼: 교체
  - 최대와 같음: 낮은 점수를 더 많이 맞힌 쪽 선택

2. 시간복잡도
- O(C(n + 10, n) * 11); n = 10일 때 약 200만

3. 자료구조
- apeach, rion, answer: vector<int> (크기 11, 인덱스 i = 10 - i점)

*/

#include <string>
#include <vector>
#include <utility>

using namespace std;

vector<int> apeach;
vector<int> rion(11);
vector<int> answer = { -1 };
int maxDiff = 0;
int n;

pair<int, int> getScore() {
    int aScore = 0, rScore = 0;
    for(int i = 0; i < 10; i++) {
        if(apeach[i] == 0 && rion[i] == 0) continue;
        
        if(apeach[i] >= rion[i]) aScore += 10 - i;
        else rScore += 10 - i;
    }
    return {aScore, rScore};
}

vector<int>& cmpScore() {
    for(int i = 10; i >= 0; i--) {
        if(rion[i] < answer[i]) return answer;
        else if(rion[i] > answer[i]) return rion;
    }
    
    // 모두 같을 경우
    return answer;
}

void bt(int start, int depth) {
    if(depth == n) {
        auto [a, r] = getScore();
        int diff = r - a;
        if(diff <= 0) return;
        
        if(diff > maxDiff) {
            maxDiff = diff;
            answer = rion;
        } else if(maxDiff == diff) {
            answer = cmpScore();
        }
        return;
    }
        
    for(int i = start; i >= 0; i--) {
        rion[10 - i]++;
        
        bt(i, depth + 1);
        
        rion[10 - i]--;
    }
}

vector<int> solution(int argN, vector<int> argInfo) {
    n = argN, apeach = move(argInfo);
    
    bt(10, 0);
    
    return answer;
}