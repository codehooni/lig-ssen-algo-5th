// #include <iostream>
// #include <string>
// #include <vector>
// #include <queue>

// using namespace std;

// /*
// 1. 출발 지점에서 목표 지점까지
// 2. n,m 격자
// 3. 직관적으로 배열 구성되어있음
// 4. 상하좌우로 인접한 칸 하나 이동
// 5. 격자 밖으로는 못 감.
// 6. 레이더 구역 칸에 들어갈 때마다 전파 재밍 장비를 1회 사용해야 함..
// 7. 다시 들어가도 1회 추가 사용함.

// 전략
// 1) 재밍으로 안 되는 경우가 있는지 봐야할 것 같은데..
// 2) 재밍할 R을 미리 정하고 들어가면 어떨까? 
// 3) 최단 거리니까 BFS로 하면 좋을 듯.
// */

// int dr[] = { -1, 1, 0, 0 };
// int dc[] = { 0, 0, -1, 1 };

// int e_pos;

// struct Point
// {
//     int r;
//     int c;
//     int k;
// };

// int Bfs(vector<string> &f, vector<vector<int>> &v, queue<Point> &q, int k)
// {
//     while(!q.empty())
//     {
//         Point curr = q.front();
//         q.pop();

//         for (int i = 0; i < 4; ++i)
//         {
//             int n_r = curr.r + dr[i];
//             int n_c = curr.c + dc[i];
//             int n_k = curr.k;

//             if (n_r >= f.size() || n_r < 0 || n_c >= f[0].length() || n_c < 0 || v[n_r][n_c]) continue;
            
//             if (f[n_r][n_c] == 'E')
//             {
//                 return v[curr.r][curr.c] + 1;
//             }
//             else if (f[n_r][n_c] == '#')
//             {
//                 v[n_r][n_c] = -1;
//                 continue;
//             }
//             else if (f[n_r][n_c] == 'R')
//             {
//                 if (curr.k > 0)
//                 {
//                     --n_k;
//                 }
//                 else
//                 {
//                     continue;
//                 }
//             }

//             q.push({n_r, n_c, n_k});
            
//             v[n_r][n_c] = v[curr.r][curr.c] + 1;
//         }
//     }

//     return -1;
// }

// int solution(vector<string> field, int k)
// {
//     e_pos = -1;

//     vector<vector<int>> visited(field.size(), vector<int>(field[0].length(), 0));
//     queue<Point> q;
//     q.push({0, 0, k});

//     // for (int i = 0; i < field.size(); ++i)
//     // {
//     //     for (int j = 0; j < field[i].length(); ++j)
//     //     {
//     //         cout << field[i][j] << " ";
//     //     }
//     //     cout << endl;
//     // }

//     return Bfs(field, visited, q, k);
// }

#include <iostream>
#include <string>
#include <vector>
#include <queue>

/*
1. 핵심 로직: BFS를 이용해서 최단 거리를 구하는데, k라는 요소가 있으므로 3차원 BFS로 접근한다.
             시간 내에 못 풀어서 최대한 풀고, AI한테 나머지를 만들어달라고 했습니다.

2. 선택 근거: 최단 거리이므로 BFS를 선택했고, 좌표 외의 요소가 있으면 상태 공간 탐색(State-Space Search) BFS로 해야한다고 알고 있다.

3. 틀린 이유: 태 공간 탐색(State-Space Search) BFS를 구현해본 적이 없어서 시간 내에 못 풂..
*/

using namespace std;

int dr[] = { -1, 1, 0, 0 };
int dc[] = { 0, 0, -1, 1 };

struct Point
{
    int r;
    int c;
    int k;   // 남은 재밍 횟수
};

int Bfs(vector<string> &f, vector<vector<vector<int>>> &v, queue<Point> &q)
{
    int n = f.size();
    int m = f[0].length();

    while (!q.empty())
    {
        Point curr = q.front();
        q.pop();

        for (int i = 0; i < 4; ++i)
        {
            int n_r = curr.r + dr[i];
            int n_c = curr.c + dc[i];
            int n_k = curr.k;

            if (n_r >= n || n_r < 0 || n_c >= m || n_c < 0) continue;

            if (f[n_r][n_c] == '#') continue;

            if (f[n_r][n_c] == 'R')
            {
                if (curr.k > 0) --n_k;
                else continue;
            }

            if (v[n_r][n_c][n_k] != -1) continue;   // 이미 같은 상태로 방문

            if (f[n_r][n_c] == 'E')
            {
                return v[curr.r][curr.c][curr.k] + 1;
            }

            v[n_r][n_c][n_k] = v[curr.r][curr.c][curr.k] + 1;
            q.push({n_r, n_c, n_k});
        }
    }

    return -1;
}

int solution(vector<string> field, int k)
{
    int n = field.size();
    int m = field[0].length();

    // S 위치 찾기
    int sr = 0, sc = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (field[i][j] == 'S') { sr = i; sc = j; }

    // visited[r][c][남은 재밍] = 거리, -1은 미방문
    vector<vector<vector<int>>> visited(n, vector<vector<int>>(m, vector<int>(k + 1, -1)));
    queue<Point> q;

    visited[sr][sc][k] = 0;
    q.push({sr, sc, k});

    return Bfs(field, visited, q);
}
