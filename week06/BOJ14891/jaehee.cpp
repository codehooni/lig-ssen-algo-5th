#include <iostream>
#include <deque>
#include <string>

using namespace std;
/*
핵심로직 : 톱니바퀴를 회전시키면서 위치를 deque를 이용하여 pop 및 push하면서 구현하였으며,
            12시를 인덱스 0으로 두면, 오른쪽은 2, 왼쪽은 항상 6번이기에 인덱스를 이용하여
            맞닿는 부분과 극이 같은지 다른지를 판단하여 회전 여부를 결정합니다.
            모든 과정을 종료한 후에는 12시방향이 인덱스 0번이므로 해당 부분을 확인하여 점수를 계산합니다.
사용근거 : 톱니바퀴를 회전시키는 문제이기에 deque를 이용하여 구현하는 것이 가장 적합하다고 생각하였으며,
            방향은 하나가 돌때 톱니의 조건에 따라 한번에 같이 돌기에 따로 설정하여 구현하였습니다.
시간복잡도 : O(K)
AI사용여부 : AI도움을 받아 학습하였습니다.
            뭔가 이렇게 굴러가면 될거같은데? 라고 생각은 들어도 구현이
            안되어 AI도움받았습니다.
*/
deque<int> gear[4];

// dir: 1이면 시계 방향, -1이면 반시계 방향
void rotateGear(int idx, int dir) {
    if (dir == 1) {
        int temp = gear[idx].back();
        gear[idx].pop_back();
        gear[idx].push_front(temp);
    } else if (dir == -1) {
        int temp = gear[idx].front();
        gear[idx].pop_front();
        gear[idx].push_back(temp);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    for (int i = 0; i < 4; ++i) {
        string s;
        cin >> s;
        for (int j = 0; j < 8; ++j) {
            gear[i].push_back(s[j] - '0');
        }
    }

    int k;
    cin >> k;


    while (k--) {
        int num, d;
        cin >> num >> d;
        num--; 

        int dir[4] = {0, 0, 0, 0};
        dir[num] = d;

     
        for (int i = num; i < 3; ++i) {
            if (gear[i][2] != gear[i + 1][6]) {
                dir[i + 1] = -dir[i];
            } else {
                break; 
            }
        }

       
        for (int i = num; i > 0; --i) {
            if (gear[i][6] != gear[i - 1][2]) {
                dir[i - 1] = -dir[i];
            } else {
                break;
            }
        }

    
        for (int i = 0; i < 4; ++i) {
            rotateGear(i, dir[i]);
        }
    }

   
    int score = 0;
    for (int i = 0; i < 4; ++i) {
        if (gear[i][0] == 1) {
            score += (1 << i);
        }
    }

    cout << score << '\n';
    return 0;
}