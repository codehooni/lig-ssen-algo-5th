#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

#define MAX_N 8

int N, A[MAX_N];

int getGapSum() {
    int sum = 0;

    for (int i = 1; i < N; i++) {
        sum += abs(A[i] - A[i - 1]);
    }

    return sum;
}

#if 1
/*
    시간 복잡도: O(N * N!)
    접근 방식 및 선택 근거: N의 범위가 작기 때문에 완전탐색으로 순서를 바꾸며 모든 간격합을 구해도 된다고 생각함
    핵심 로직: c++ 순열 라이브러리를 활용해 요소의 순서를 바꿔가며 간격합을 구하고 최댓값을 찾음
*/

int solution(int _) {
    int ans = -1;
    
    sort(A, A + N);

    do {
        ans = max(ans, getGapSum());
    } while(next_permutation(A, A + N));

    return ans;
}

#else
/*
    시간 복잡도: 상동
    접근 방식 및 선택 근거: 상동
    핵심 로직: c++ 순열 라이브러리를 사용하지 않고 재귀함수로 경우의 수를 탐색하며 최댓값을 구함
*/

int solution(int start) {
    static int ans = -1;

    if (start == N) {
        ans = max(ans, getGapSum());
        return ans;
    }

    for (int i = start; i < N; i++) {
        swap(A[i], A[start]);
        solution(start + 1);
        swap(A[i], A[start]);
    }

    return ans;
}
#endif

void input_data() {
    cin >> N;
    for (int i = 0; i < N; i++) {
        cin >> A[i];
    }
}

int main(void) {
    input_data();
    cout << solution(0) << endl;
    return 0;
}