#include <bits/stdc++.h>
using namespace std;
//1. 핵심 로직: A와 B 각각의 모든 부 배열 합을 구해서 sumA, sumB에 담는다.
//              시작 i를 고정하고 끝 j를 늘려 가며 이어서 더해서, 매번 처음부터 다시 더하지 않는다.
//              sumB를 정렬해 두고, A의 합 a마다 짝이 되어야 하는 값 need = T - a를 구한다.
//              lower_bound(need 이상이 처음 나오는 곳)와 upper_bound(need보다 큰 값이 처음 나오는 곳)를 빼서
//              sumB 안에 need와 같은 값이 몇 개인지 세고, 그 개수를 모두 더한다.
//2. 선택 근거: 부 배열 합이 A, B 각각 약 50만 개라, 모든 쌍을 비교하면 2,500억 번이 되어 시간 초과가 난다.
//              A의 합 a를 정하면 B에서 필요한 합은 T - a 하나로 정해지므로, 그 값의 개수만 빠르게 세면 된다.
//              sumB를 정렬하면 같은 값이 한곳에 모여서, 이분 탐색으로 그 덩어리의 시작과 끝을 찾아 개수를 바로 구할 수 있다.
//              원소에 음수가 있어서 구간을 늘리면 합이 커진다는 보장이 없으므로, 투 포인터 대신 정렬 + 이분 탐색을 썼다.
//              답이 최대 약 2,500억이고 T - a가 int 범위를 넘을 수 있어서, 합과 답을 long long으로 저장했다.
//3. 시간 복잡도: O(n^2 log m^2) (부 배열 합 구하기 n^2 + m^2, sumB 정렬, A의 합마다 이분 탐색)

int A[1001], B[1001];

int main(void){
    long long T;
    int n, m;
    cin >> T;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> A[i];
    cin >> m;
    for (int i = 0; i < m; i++) cin >> B[i];

    // 1. A의 모든 부 배열 합 구하기
    vector<long long> sumA;
    for (int i = 0; i < n; i++) {
        long long s = 0;
        for (int j = i; j < n; j++) {
            s += A[j];              // i번부터 j번까지의 합
            sumA.push_back(s);
        }
    }
    // 2. B의 모든 부 배열 합 구하기
    vector<long long> sumB;
    for (int i = 0; i < m; i++) {
        long long s = 0;
        for (int j = i; j < m; j++) {
            s += B[j];
            sumB.push_back(s);
        }
    }

    // 3. B의 합들을 정렬해 두고, A의 합마다 짝이 되는 값(T - a)이 몇 개인지 찾기
    sort(sumB.begin(), sumB.end());

    long long answer = 0;
    for (long long a : sumA) {
        long long need = T - a;
        auto lo = lower_bound(sumB.begin(), sumB.end(), need);   // need 이상이 처음 나오는 곳
        auto hi = upper_bound(sumB.begin(), sumB.end(), need);   // need 초과가 처음 나오는 곳
        answer += hi - lo;                                       // need와 같은 값의 개수
    }

    cout << answer << "\n";
    return 0;
}
