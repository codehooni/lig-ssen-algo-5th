#include <iostream>
#include <algorithm>

/*
1 <= K <= 100
N극 : 0 
S극 : 1

시계방향 : 1 
반시계방향 : -1
톱니바퀴의 상태: 12시방향부터 시계방향으로 주어짐

핵심 로직: 톱니바퀴의 상태를 관리할 구조체와 톱니바퀴 하나의 상태를 변경했을 때 인접 톱니바퀴의 상태까지 연쇄적으로 변경되도록 하는 재귀 함수 
선택 근거: 
1. 입력의 크기와 반복횟수가 많지 않기 때문에 시간제약의 부담이 적다고 생각했습니다.
2. 톱니바퀴의 상태관리가 핵심이라 생각했고 톱니바퀴가 인접 톱니바퀴를 알아야 하기 때문에 연결리스트처럼 톱니바퀴가 인접 톱니바퀴의 주소를 알면 편하겠다고 생각을 했습니다.
*/


using namespace std;

int K;
int check[5];

struct Node {
    int state;
    Node* prev;
    Node* next;
};

Node wheel, wheel_1, wheel_2, wheel_3, wheel_4;
Node* arr[] = {&wheel, &wheel_1, &wheel_2, &wheel_3, &wheel_4};

void input_data() {
    for (int i = 1; i <= 4; i++) {
        cin >> arr[i]->state;

        arr[i]->prev = (i == 1) ? nullptr : arr[i - 1];
        arr[i]->next = (i == 4) ? nullptr : arr[i + 1];
    }

    cin >> K;
}

void rotate_clock(int& state) {
    state = (state / 10) + (state % 10) * 10000000;
}

void rotate_counterclockwise(int& state) {
    state = (state / 10000000) + (state % 10000000) * 10;
}

void rotation(Node* n, int dir, int num) {
    if (check[num] != 0) return;

    check[num] = dir;

    int left_pole = (n->state / 10) % 10;
    int right_pole = (n->state / 100000) % 10;

    if (n->prev != nullptr) {
        int prev_pole = (n->prev->state / 100000) % 10;

        if (left_pole != prev_pole) {
            rotation(n->prev, -dir, num - 1);
        }
    }

    if (n->next != nullptr) {
        int next_pole = (n->next->state / 10) % 10;

        if (right_pole != next_pole) {
            rotation(n->next, -dir, num + 1);
        }
    }
}

void cal_result() {
    int result = (wheel_1.state / 10000000) + (wheel_2.state / 10000000) * 2 + (wheel_3.state / 10000000) * 4 + (wheel_4.state / 10000000) * 8;
    cout << result << '\n';
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int num, dir;

    input_data();

    while (K--) {
        cin >> num >> dir;

        fill(check, check + 5, 0);

        rotation(arr[num], dir, num);

        for (int i = 1; i <= 4; i++) {
            if (check[i] == 1) {
                rotate_clock(arr[i]->state);
            }
            else if (check[i] == -1) {
                rotate_counterclockwise(arr[i]->state);
            }
        }
    }

    cal_result();

    return 0;
}