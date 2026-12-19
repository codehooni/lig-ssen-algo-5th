#include <bits/stdc++.h>
using namespace std;
//1. 핵심 로직: 지도를 입력받으면서 집(1)과 치킨집(2)의 좌표를 각각 hr/hc, cr/cc 배열에 따로 모아 둔다.
//              comb(depth, start)로 치킨집 중 M개를 고르는 모든 조합을 만들고, 고른 치킨집 번호를 pick에 담는다.
//              다음 치킨집은 방금 고른 것 뒤(i + 1)부터 골라서 같은 조합이 두 번 나오지 않게 한다.
//              M개를 다 고르면(depth == M) 집마다 고른 치킨집들과의 거리 |r1 - r2| + |c1 - c2| 중 가장 작은 값을 구하고,
//              그 값을 모두 더해 도시의 치킨 거리를 만든 뒤, 지금까지의 최솟값보다 작으면 바꾼다.
//2. 선택 근거: 치킨집은 최대 13개이고 남길 치킨집의 순서는 상관없으므로, M개를 고르는 조합 문제다.
//              벽이나 장애물이 없어서 거리는 BFS 없이 공식으로 바로 구할 수 있다.
//              매번 지도 전체를 훑지 않도록 집과 치킨집 좌표만 미리 모아 두었다.
//              최솟값을 찾기 때문에 best와 answer는 int의 가장 큰 값인 INT_MAX에서 시작했다.
//3. 시간 복잡도: O(C(K, M) * H * M) (K = 치킨집 수, H = 집 수. 조합마다 집과 고른 치킨집의 거리를 모두 계산)

int N, M;
int hr[100], hc[100], hCnt = 0;   // 집 위치 (행, 열), 개수
int cr[13], cc[13], cCnt = 0;     // 치킨집 위치 (행, 열), 개수
int pick[13];                     // 고른 치킨집 번호
int answer = INT_MAX;             // 최솟값을 찾으니까 int의 가장 큰 값으로 시작

void comb(int depth, int start){
    if(depth == M){                              // M개를 다 골랐으면
        int total = 0;
        for(int h = 0; h < hCnt; h++){           // 집마다
            int best = INT_MAX;                  // 이 집의 가장 가까운 치킨 거리
            for(int j = 0; j < M; j++){          // 고른 치킨집 중 가장 가까운 것
                int c = pick[j];
                int d = abs(hr[h] - cr[c]) + abs(hc[h] - cc[c]);
                if(d < best) best = d;
            }
            total += best;                       // 그 집의 치킨 거리를 더함
        }
        if(total < answer) answer = total;
        return;
    }
    for(int i = start; i < cCnt; i++){
        pick[depth] = i;
        comb(depth + 1, i + 1);
    }
}

int main(void){
    cin >> N >> M;
    for(int r = 0; r < N; r++){
        for(int c = 0; c < N; c++){
            int x; cin >> x;
            if(x == 1){ hr[hCnt] = r; hc[hCnt] = c; hCnt++; }
            else if(x == 2){ cr[cCnt] = r; cc[cCnt] = c; cCnt++; }
        }
    }
    comb(0, 0);
    cout << answer << "\n";
    return 0;
}
