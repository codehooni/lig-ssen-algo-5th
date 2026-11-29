#include <string>
#include <vector>
#include <algorithm>
using namespace std;

/*

핵심 로직
종료 시각이 빠른 구간부터 본다. 첫 구간의 종료 시각에 한 번 가동하고, 그 시각을 p_e에 저장한다.
다음 구간의 시작 시각이 p_e + d보다 크면 한 번 더 가동하고, p_e를 그 구간의 종료 시각으로 바꾼다.

선택 근거
처음에는 시작 시각으로 정렬하고, 바로 앞 구간의 끝에 d를 더해서 다음 구간까지 닿는지 봤다.
그러다 보니 응? 이미 처리한 구간도 다음 비교에서는 거기서 새로 가동한 것처럼 계산하고 있었다.
그래서 실제로 가동할 때만 p_e를 바꾸도록 했다.

가장 먼저 끝나는 구간은 늦어도 그 구간의 끝에서는 가동해야 한다.
어차피 그때 가동해도 해당 구간은 포함되니까, 종료 시각에 맞추면 뒤쪽으로 최대한 멀리 닿을 수 있다.
그리고 p_e랑 d는 각각 최대 20억이라 더하면 int 범위를 넘을 수 있어서 p_e는 long long으로 뒀다.

AI 활용
반례를 확인하고 정렬 기준이랑 p_e를 갱신하는 위치를 고치는 데 도움을 받았습니다.

실패 사유
시작 시각으로 정렬하고 바로 앞 구간의 종료 시각을 기준으로 삼았다.
새로 가동하지 않았는데도 비교 기준이 바뀌어서 가동 횟수를 적게 셀 수 있었다.

*/

int solution(vector<vector<int>> drones, int d)
{
    // 여기에 코드를 작성하세요.
    int answer = 1;

    sort(drones.begin(), drones.end(), [](const vector<int> &a, const vector<int> &b)
         { return a[1] < b[1]; });
    long long p_e = drones[0][1];
    for (int i = 1; i < drones.size(); i++)
    {
        if (p_e + d < drones[i][0])
        {
            answer++;
            p_e = drones[i][1];
        }
    }
    return answer;
}
