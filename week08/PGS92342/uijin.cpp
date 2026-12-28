#include <string>
#include <vector>
#include <bitset>
#include <algorithm>
using namespace std;

// 접근 방식 : 
// 1. 1~10점 과녁에서 라이언이 선택할 수 있는 유효한 경우는
//      어피치보다 한 발 많이 명중해 점수를 획득하거나, 점수 획득을 포기하는 두 가지이다.
//      그 외의 화살 배분은 점수 획득 결과에 영향을 주지 않으므로, 다른 과녁에 배분할 수 있도록 화살을 최소한으로 사용한다.
// 2. bitset을 사용하여 2^10개의 화살 배분 배열을 생성한다.
//      11개 과녁의 화살 합계가 n이 되도록 0점 과녁의 값을 조정한다. 이 값이 0 이상이어야 실현 가능한 배열이다.
// 3. 실현 가능한 모든 배열에 대응하는 점수차를 계산하여 최대 점수차와 그에 대응하는 배열들을 저장한다.
// 4. 최대 점수차를 갖는 배열들을 낮은 점수 과녁의 화살 개수부터 내림차순으로 비교하여 정렬한 뒤 첫 번째 배열을 반환한다.
// 
// 자료 구조 : 
// - bitset<10> : 각 과녁의 점수 획득 여부를 표현하기 위해 사용.
// - vector<int> : 각 과녁에 배정된 화살 개수를 저장하기 위해 사용.
// - vector<vector<int>> : 최대 점수차에 대응하는 배열들을 저장하기 위해 사용.
// - struct : 최대 점수차와 이에 대응하는 배열들을 함께 관리하기 위해 사용.
// 
// 시간 복잡도 : O(M * 2^M + M * K * log K).
// M : 점수 획득 여부를 결정할 과녁의 개수(10).
// K : 최대 점수차를 갖는 유효 배열의 개수.

// 최대 점수차와 그에 해당하는 화살 배분 배열들을 관리하기 위한 구조체.
struct point_and_scores {
    int max_score_diff;
    vector<vector<int>> score_maps;
};

// 화살 개수 n, 어피치의 화살 배분 배열(사이즈 11), 정수 m(0~1023)이 주어질 때, 비트값(m)에 대응하는 라이언의 화살 배분 배열(사이즈 11)을 반환하는 함수.
vector<int> lion_scores(int n, const vector<int>& info, int m) {
    vector<int> answer(11);
    bitset<10> check(m);
    int adds = 0;
    for (int i = 0;i < 10;i++) {
        answer[i] = check[i] * (info[i] + 1);
        adds += answer[i];
    }
    // 총합이 n이 되도록 0점 과녁의 화살 개수 조정. 이 값이 음수면 실현 불가.
    answer[10] = n - adds;

    return answer;
}

// 어피치 화살 배분 배열과 라이언 화살 배분 배열이 주어질 때 라이언이 획득 가능한 점수차를 반환하는 함수.
int score_diff(const vector<int>& peach, const vector<int>& lion) {
    int lion_score = 0;
    int peach_score = 0;

    for (int i = 0;i <= 9;i++) {
        if (0 < peach[i] && lion[i] <= peach[i]) { peach_score += 10 - i; }
        else if (0 < lion[i] && lion[i] > peach[i]) { lion_score += 10 - i; }
    }

    return lion_score - peach_score;
}
// 1024개의 화살 배분 배열을 탐색하며 최대 점수차와 그에 대응하는 라이언의 화살 배분 배열 벡터를 갱신하는 함수.
// 생성된 화살 배분 배열이 실현 가능할 때, 기존 점수차 이상일 경우 화살 배분 배열 저장.
point_and_scores searching(int n, const vector<int>& info) {
    point_and_scores answer = { 1,{} }; // 점수차가 0일 때도 못 이긴 것으로 간주하니 삽입되지 않도록 점수차의 초기치를 1로 지정.

    for (int i = 0;i <= 1023;i++) {
        vector<int> current_arrows = lion_scores(n, info, i);    // 해당하는 화살 배분 배열.
        if (current_arrows[10] < 0) { continue; }    // 0점 과녁의 화살 개수가 음수일 경우 실현 불가이므로 탐색 대상에서 제외.

        int this_score_diff = score_diff(info, current_arrows); // 생성 배열에 따른 점수차 계산.

        if (answer.max_score_diff < this_score_diff) {   // 새 점수차가 기존 값보다 크면 구조체 초기화 후 삽입.
            answer = { this_score_diff,{ current_arrows } };
        }
        else if (answer.max_score_diff == this_score_diff) { // 기존 점수차와 같을 경우 해당 화살 배분 배열을 삽입.
            answer.score_maps.push_back(current_arrows);
        }
    }
    return answer;
}

// 화살 배분 배열 벡터를 낮은 점수 과녁의 값부터 내림차순으로 정렬하기 위한 bool 함수.
bool compare_arrow_counts(const vector<int>& v1, const vector<int>& v2) {
    for (int i = 10;1 <= i;i--) {
        if (v1[i] != v2[i]) { return v1[i] > v2[i]; }
    }return false;
}

vector<int> solution(int n, vector<int> info) {
    point_and_scores answer = searching(n, info);

    if (answer.score_maps.empty()) { return { -1 }; }
    else {
        sort(answer.score_maps.begin(), answer.score_maps.end(), compare_arrow_counts);
        return answer.score_maps[0];
    }
}