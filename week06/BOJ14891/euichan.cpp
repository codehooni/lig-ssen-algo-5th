#include <iostream>
#include <array>
#include <memory>
#include <cstdint>

using namespace std;

/*
 1. 핵심 로직 : 비트 시프팅으로 톱니바퀴의 회전과 톱니 확인을 구현함.
 2. 선택 근거
    1) 알고리즘 : 톱니바퀴 1 ~ 4에 각각 1, 2, 4, 8의 배수가 할당되어있고, NS가 2진수(0, 1만 있는 값)이므로 자연스레 2진수 연산을 떠올렸다.
    2) 자료구조 : 비트 시프팅시의 실수를 줄이기 위해 cstdint 라이브러리에 있는 uintx_t 자료형을 사용했다.
 3. 시간 복잡도 : O(K);
*/

/*
1. 8개의 톱니를 가지고 있는 톱니 바퀴 4개 일렬로
2. N 혹은 S극
3. 번호가 매겨짐 왼쪽 1 ~ 오른쪽 4
4. 총 k번 회전, 회전은 한 칸을 기준으로
5. CW, CCW
6. 회전시킬 톱니와 회전 방향 결정해야 함.
7. 회전 상호 작용
    다른 극 -> 반대 방향으로 회전
    같은 극 -> 회전 안 함
8. 초기 상태, 회전 시킨 방법 -> 최종 상태

비트 시프팅을 하는 것이 좋겠다. 10001의 아이디어를 사용하면 좋을 듯

점수 채점 방식
-> S극 1, 2, 4, 8 -> 여기서도 2진수를 힌트로 얻을 수 있을 듯
*/
class Gear
{
    private:
        uint8_t status;

    public:
        Gear(uint8_t init_val)
        {
            status = init_val;
        }

        bool GetThreeOClock(void)
        {
            return (status >> 5 & 0x01);
        }

        bool GetNineOClock(void)
        {
            return (status >> 1 & 0x01);
        }

        bool GetTwelveOClock(void)
        {
            return (status >> 7 & 0x01);
        }

        void CW(void)
        {
            uint16_t temp = (status << 8 | status);
            status = static_cast<uint8_t>(temp >> 1);
        }

        void CCW(void)
        {
            uint16_t temp = (status << 8 | status);
            status = static_cast<uint8_t>(temp >> 7);
        }
};

void ChainReaction(array<unique_ptr<Gear>, 4> &gs, int start_num, int dir)
{ 
    // 비교가 다 끝난 다음에 돌려야 함
    // 주변 탐색해야 함.
    // 왼쪽부터 탐색
    int idx = start_num;
    int prev_dir = dir;

    int arr[4] = { 0, 0, 0, 0 };

    arr[start_num] = dir;

    while (idx > 0)
    {
        if (gs[idx]->GetNineOClock() != gs[idx - 1]->GetThreeOClock())
        {
            if (prev_dir == 1) arr[--idx] = -1;
            else arr[--idx] = 1;

            prev_dir = prev_dir == 1 ? -1 : 1;
        }
        else break;
    }

    // 오른쪽 탐색
    idx = start_num;
    prev_dir = dir;

    while (idx < 4 - 1)
    {
        if (gs[idx]->GetThreeOClock() != gs[idx + 1]->GetNineOClock())
        {
            if (prev_dir == 1) arr[++idx] = -1;
            else arr[++idx] = 1;

            prev_dir = prev_dir == 1 ? -1 : 1;
        }
        else break;
    }

    for (int i = 0; i < 4; ++i)
    {
        if (!arr[i]) continue;
        else if (arr[i] == 1) gs[i]->CW();
        else gs[i]->CCW();
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    //freopen("test.txt", "r", stdin);

    array<unique_ptr<Gear>, 4> gears;

    for (int i = 0; i < 4; ++i)
    {
        string status;
        cin >> status;

        uint8_t temp = 0;

        for (int j = 0; j < status.length(); ++j)
        {
            temp = (temp << 1) + (status[j] - '0');
        }

        // cout << bitset<8>(temp) << '\n';
        gears[i] = make_unique<Gear>(temp);
    }

    int K;

    cin >> K;

    for (int i = 0; i < K; ++ i)
    {
        int num, dir;
        cin >> num >> dir;
        ChainReaction(gears, num - 1, dir);
    }

    int sum = 0;

    for (int i = 0; i < 4; ++i)
    {
        sum += (gears[i]->GetTwelveOClock() << i);
    }

    cout << sum << '\n';

    return 0;
}