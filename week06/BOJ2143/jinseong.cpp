#include <iostream>
#include <unordered_map>
#include <vector>
#include <sstream>

using namespace std;

/*
    시간 복잡도: O(N^2 + M^2)
    접근 방식 및 선택 근거:
        1. 각 배열의 부 배열합이 반복 사용되므로 부분합(Prefix Sum)을 이용해야겠다고 생각함
        2. 부 배열합의 쌍을 단순 비교해 구하려면 연산 수가 대략 100만^2이 나올 수 있음
            따라서, 해시테이블에 값을 카운트하여 경우의 수를 구해야겠다고 생각함
    핵심 로직:
        1. 주어진 배열 A, B 각각에 대해 부분합을 구함
        2. A, B 각각 모든 부분합의 값을 해시테이블에 카운트함
        3. A 기준으로 해시테이블을 순회하며 A, B 두 부배열합이 T가 되는 경우를 카운트함
*/

#define A 0
#define B 1

int T, len[2];
vector<int> pSum[2] = {{ 0 }, { 0 }};
unordered_map<int, int> subSumCnt[2];

void solution() {
    long long answer = 0;

    for (int i = 0; i < 2; i++) {
        int n = pSum[i].size();

        for (int s = 0; s < n; s++) {
            for (int e = s + 1; e < n; e++) {
                subSumCnt[i][pSum[i][e] - pSum[i][s]] += 1;
            }
        }
    }

    for (auto &p : subSumCnt[A]) {
        answer += (long long)p.second * subSumCnt[B][T - p.first];
    }

    cout << answer << endl;
}

void input_data() {
    string tmp;
    int num;
    
    cin >> T;
    for (int i = 0; i < 2; i++) {
        cin >> len[i];
        getchar(); // buffer flush 
        getline(cin, tmp);
        stringstream ss(tmp);
        while (ss >> num) pSum[i].push_back(pSum[i].back() + num);
    }
}

int main(void) {
    input_data();
    solution();
    return 0;
}