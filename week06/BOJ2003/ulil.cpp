#include <bits/stdc++.h>
using namespace std;
//1. 핵심 로직: 구간의 시작(start)과 끝(end) 두 화살표를 맨 앞에 두고, 구간 [start, end)의 합(sum)을 관리한다.
//              sum이 M보다 크거나 같으면 맨 앞 수를 빼고 start를 한 칸 옮긴다.
//              sum이 M보다 작으면 다음 수를 더하고 end를 한 칸 옮기며, 더 넣을 수가 없으면(end == N) 끝낸다.
//              화살표를 움직일 때마다 sum이 M과 같은지 확인해서 경우의 수를 센다.
//2. 선택 근거: 구간을 늘리면 합이 무조건 커지고, 줄이면 무조건 작아진다.
//              그래서 합이 M보다 작은지 큰지만 보고 어느 화살표를 움직일지 정할 수 있는 투 포인터를 썼다.
//              두 화살표 모두 오른쪽으로만 움직이므로 각각 최대 N번씩만 움직인다.
//              합이 M과 같을 때도 start를 움직여야 다음 구간을 찾으러 갈 수 있어서 sum >= M으로 묶었다.
//              sum >= M을 end == N보다 먼저 확인해야 끝에 도착한 뒤에도 앞에서 줄여 가며 남은 구간을 확인할 수 있다.
//              구간 합은 최대 30,000 x 10,000 = 3억이라 int로 충분하다.
//3. 시간 복잡도: O(N) (start와 end가 각각 최대 N번씩 이동)

int A[10001];

int main(void){
    int N, M;
    cin >> N >> M;
    for (int i = 0; i < N; i++) cin >> A[i];

    int start = 0, end = 0;   // 구간은 [start, end) : start부터 end 바로 앞까지
    int sum = 0;              // 지금 구간의 합
    int cnt = 0;              // 합이 M인 경우의 수

    while (true) {
        if (sum >= M) {                 // 크거나 같으면 → 앞에서 하나 빼기
            sum -= A[start++];
        }
        else if (end == N) {            // 작은데 더 넣을 수가 없으면 → 끝
            break;
        }
        else {                          // 작으면 → 뒤에 하나 더하기
            sum += A[end++];
        }

        if (sum == M) cnt++;            // 움직일 때마다 확인
    }

    cout << cnt << "\n";
    return 0;
}
