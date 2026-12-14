#include <iostream>
#include <string>
#include <vector>
#include <deque>

using namespace std;

/*
    시간 복잡도: O(K)
    접근 방식 및 선택 근거:
        1. 극값이 0,1이고 톱니 수가 8개이므로 이진수로 해석해 unsigned char로 비트연산을 해야겠다고 생각함
        2. 주어진 테스트 케이스마다 좌측과 우측의 회전할 톱니바퀴를 구하고 회전시켜야겠다고 생각함
    핵심 로직:
        1. 각 톱니바퀴 간 상호작용을 쉽게 이해하기 위해 클래스로 정의
        2. 주어진 톱니바퀴 상태를 8비트 이진수로 해석해서 톱니바퀴 객체 생성
        3. 테스트 케이스마다 회전하는 톱니바퀴의 좌측, 우측 회전할 톱니바퀴를 수집
        4. 회전할 톱니바퀴를 방향에 맞춰 회전시킴
        5. 각 톱니바퀴의 12시 방향 극값으로 점수를 계산해 출력
*/

#define RIGHT 5
#define LEFT 1

class Gear {
    private:
        unsigned char state;
    public:
        Gear() {}
        Gear(string &binStr) {
            state = stoi(binStr, nullptr, 2);
        }

        unsigned char rightPole() {
            return (state >> RIGHT) & 1; // 톱니바퀴 우측 극값
        }

        unsigned char leftPole() {
            return (state >> LEFT) & 1; // 톱니바퀴 좌측 극값
        }

        void turnRight() {
            state = (state << 7) | (state >> 1);
        }

        void turnLeft() {
            state = (state << 1) | (state >> 7);
        }

        int pole12() {
            return (int)(state >> 7); // 톱니바퀴 12시 방향 극값
        }
};

void solution() {
    int answer = 0;
    vector<Gear> gears;
    string tmp;
    int K, num, dir;

    for (int i = 0; i < 4; i++) {
        getline(cin, tmp);
        gears.push_back(Gear(tmp));
    }

    cin >> K;
    for (int i = 0; i < K; i++) {
        cin >> num >> dir;
        deque<pair<Gear&, int>> q = {{ gears[--num], dir }}; // 톱니바퀴 번호를 0번부터 시작하기 위해 1감소
        int l = num - 1, r = num + 1; // 좌측, 우측 톱니바퀴 시작 번호
        
        // 회전할 좌측 톱니바퀴들을 수집
        while (l >= 0 && gears[l].rightPole() != q.front().first.leftPole()) {
            q.push_front({ gears[l--], -q.front().second });
        }
        
        // 회전할 우측 톱니바퀴들을 수집
        while (r < 4 && gears[r].leftPole() != q.back().first.rightPole()) {
            q.push_back({ gears[r++], -q.back().second });
        }

        // 톱니바퀴들을 회전시켜 상태 변경
        for (auto p : q) {
            Gear &gear = p.first;
            if (p.second == 1) gear.turnRight();
            else gear.turnLeft();
        }
    }

    // 톱니바퀴의 12시 극값으로 점수 계산
    for (int i = 0; i < 4; i++) {
        answer += gears[i].pole12() << i;
    }

    cout << answer << endl;
}

int main(void) {
    solution();
    return 0;
}