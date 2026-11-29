#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// 1. 핵심 로직: 각 드론의 끝점을 기준으로 정렬하고 처음 드론의 끝점을 마지막 가동점으로 설정한 다음
//              다음 드론의 양 끝점과 비교 연산하여 다음 드론이 격추 됐는지 확인하고
//              비교 연산에 걸리지 않으면 다시 현재 드론의 끝점을 마지막 가동점으로 설정하고 answer++;
// 2. 선정 이유: 단속 카메라 문제의 정답에 대한 기억을 더듬다가 간신히 구현해냈습니다.
//              단속 카메라 문제도 처음 접했을 때 저에게 어려워서 지훈씨의 코드를 보고 분석했었습니다..
//              테스트 볼 때는 (else if 분기가 하나 부족 + 자료형에 의한 오버플로) 때문에 오답이 된 것으로 판명났습니다.
// 3. 시간 복잡도: O(NlogN) <- 정렬이 최대 시간복잡도
int solution(vector<vector<int>> drones, int d) {
    // 여기에 코드를 작성하세요.
    int result = 0;
    sort(drones.begin(), drones.end(), [](vector<int> a, vector<int> b)
                                        {
                                            return a[1] < b[1];
                                        });
    // for(int i = 0; i < drones.size(); i++)
    // {
    //     for(int j = 0; j < drones[0].size(); j++) 
    //     {
    //         cout << drones[i][j] << " ";
    //     }
    //     cout << endl;
    // }
    //원래 lastGadong의 자료형은 int 였음. 오답 포인트
    long long lastGadong = -2000000002;
    auto iter = drones.begin();
    auto end = drones.end();
    lastGadong = (*iter++)[1];
    result++;
    while(iter != end)
    {
        //위에서 말한 비교 연산의 시작입니다.
        //모의 테스트 볼 때는 가동점이 다음 드론의 범위 내에 있는지,
        //그리고 가동점 + d 지점이 다음 드론의 범위 내에 있는지만 확인했기 때문에 오답
        //모의 테스트 후에 다음 드론의 범위가 가동점과 가동점 + d 사이에 있는지 까지 확인하니 정답
        if((*iter)[0] <= lastGadong && lastGadong <= (*iter)[1])
            iter++;
        else if((*iter)[0] <= lastGadong + d && lastGadong + d <= (*iter)[1])
            iter++;
        //아래의 else if문을 추가하니 성공.
        else if(lastGadong <= (*iter)[0] && (*iter)[1] <= lastGadong + d)
            iter++;
        else
        {
            result++;
            lastGadong = (*iter++)[1];
        }
    }
    return result;
}
