#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#define MAX_N (50 + 2)
#define MAX_M (50 + 2)

using namespace std;

/*
 1. 핵심 로직 : 단순 구현
 2. 선택 근거
    1) 알고리즘
        a. 최단 거리가 아니고, 방문한 곳을 다시 방문 못 하는 것도 아니어서 단순 구현으로 풀었다.
    2) 자료구조
        a. 단순히 맵과 방문 배열을 만드는 것이므로 정적 배열로 선언했다.
 3. 시간 복잡도 : O(N*M)
*/

/*
1. 로봇 청소기와 방의 상태 -> 청소하는 영역의 개수
2. N M 직사각형
3. 바라보는 방향 존재
4. 동서남북 중 하나
5. 각 칸은 r,c
가장 북쪽, 서쪽 (0,0) -> 1,1로 만들 예정이긴 함.

동작 과정
1) 현재 칸이 아직 청소 X -> 현재 칸 청소
2) 4칸 중 청소되지 않음 빈 칸이 없으면?
    a) 바라보는 방향으로 후진
    b) 후진 불가면 멈추기
3) 빈칸이 있으면
    i) 반시계 90도 회전
    ii) 앞쪽 칸이 청소되지 않은 빈 칸일 경우 한 칸 전진
    iii) 1번으로 복귀

방향 북동남서 0123
*/

int dr[] = {-1, 0, 1, 0};
int dc[] = {0, 1, 0, -1};

int room[MAX_N][MAX_M];
int visited[MAX_N][MAX_M];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    // freopen("test.txt", "r", stdin);

    int N, M;
    cin >> N >> M;

    int r, c, d;
    cin >> r >> c >> d;
    
    for (int i = 0; i < N; ++i)
    {
        for (int j = 0; j < M; ++j)
        {
            cin >> room[i][j];
            visited[i][j] = room[i][j];
        }
    }

    int count = 0;

    // 1) 현재 칸이 아직 청소 X -> 현재 칸 청소
    // 2) 4칸 중 청소되지 않음 빈 칸이 없으면?
    //     a) 바라보는 방향으로 후진
    //     b) 후진 불가면 멈추기
    // 3) 빈칸이 있으면
    //     i) 반시계 90도 회전
    //     ii) 앞쪽 칸이 청소되지 않은 빈 칸일 경우 한 칸 전진
    //     iii) 1번으로 복귀
    int c_r = r;
    int c_c = c;
    int c_d = d;

    while(1)
    {
        if (!visited[c_r][c_c])
        {
            ++count;
            visited[c_r][c_c] = 1;
        }
        
        bool is_ok = false;
        
        for (int i = 1; i <= 4; ++i)
        {
            int n_d = c_d - i;
            if (n_d < 0) n_d += 4;
            
            int n_r = c_r + dr[n_d];
            int n_c = c_c + dc[n_d];
            
            if (n_r < 0 || n_r >= N || n_c < 0 || n_c >= M) continue;
            
            if (!visited[n_r][n_c])
            {
                is_ok = true;
                c_r = n_r;
                c_c = n_c;
                c_d = n_d;
                break;
            }
        }
        
        if (!is_ok)
        {
            int n_r = c_r - dr[c_d];
            int n_c = c_c - dc[c_d];
            
            if (visited[n_r][n_c])
            {
                if (room[n_r][n_c])
                {
                    break;
                }
                else
                {
                    c_r = n_r;
                    c_c = n_c;
                }
            }
        }
    }

    cout << count << '\n';

    return 0;
}