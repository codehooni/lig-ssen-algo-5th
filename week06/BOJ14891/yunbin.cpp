#include <iostream>
#include <string>
using namespace std;

/*

핵심 로직
톱니는 입력 순서대로 저장하고, 지금 12시에 있는 톱니의 인덱스만 기억한다.
12시 기준으로 오른쪽은 두 칸, 왼쪽은 여섯 칸 떨어져 있고 인덱스는 8로 나눈 나머지로 구한다.
회전 명령이 들어오면 지정된 톱니바퀴부터 양옆으로 맞닿은 극을 비교한다.
극이 같으면 그쪽은 멈추고, 다르면 옆 톱니바퀴의 회전 방향을 반대로 기록한다.
회전 방향을 다 정한 뒤 12시 인덱스를 갱신하고, 모든 명령이 끝나면 12시가 S극인 바퀴의 점수를 더한다.

선택 근거
결국 확인하는 곳은 12시와 좌우에 맞닿은 톱니였다. 12시가 어디인지 알면 좌우도 바로 알 수 있어서
톱니 배열은 그대로 두고 12시 인덱스만 움직였다. 시계 방향으로 돌리면 기존 12시 바로 왼쪽에 있던 톱니가
새 12시가 되니까 인덱스에서는 1을 빼게 된다.

이웃을 확인하면서 바로 돌리면 다음 이웃을 비교할 때 이미 바뀐 극을 보게 된다.
그래서 이번 명령에서 어느 바퀴가 어느 쪽으로 도는지 먼저 적어 두고, 확인이 끝나면 한꺼번에 돌렸다.

시간 복잡도
명령마다 톱니바퀴 4개만 확인하고 갱신해서 명령 K번에 총 O(K)이다.

AI 활용
글 정리에 도움을 받았다.

*/

struct Gear
{
    int position[8];
    int index = 0;

    void init()
    {
        string s;
        cin >> s;

        for (int i = 0; i < 8; i++)
        {
            position[i] = s[i] - '0';
        }
    }

    int left()
    {
        return position[(index + 6) % 8];
    }

    int right()
    {
        return position[(index + 2) % 8];
    }
};

void moveIndex(Gear &g, int dir)
{
    g.index = (g.index - dir + 8) % 8;
}

void moveGear(Gear gear[], int direction, int num)
{
    int moveMent[4] = {0};
    moveMent[num] = direction;

    // 왼쪽 이웃 검사
    for (int i = num; i > 0; i--)
    {
        if (gear[i].left() == gear[i - 1].right())
            break;

        moveMent[i - 1] = -moveMent[i];
    }

    // 오른쪽 이웃 검사
    for (int i = num; i < 3; i++)
    {
        if (gear[i].right() == gear[i + 1].left())
            break;

        moveMent[i + 1] = -moveMent[i];
    }

    // 회전해야할 것들 회전해버리자
    for (int i = 0; i < 4; i++)
    {
        moveIndex(gear[i], moveMent[i]);
    }
}

int main(void)
{
    Gear gear[4];
    int result = 0;
    int n;

    for (int i = 0; i < 4; i++)
    {
        gear[i].init();
    }

    cin >> n;

    // 회전 로직
    for (int i = 0; i < n; i++)
    {
        int num, direction;
        cin >> num >> direction;

        moveGear(gear, direction, num - 1);
    }

    for (int i = 0; i < 4; i++)
    {
        result += gear[i].position[gear[i].index] == 1
                      ? (1 << i)
                      : 0;
    }

    cout << result;

    return 0;
}
