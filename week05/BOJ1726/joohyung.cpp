#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#define MAX (100)

using namespace std;
// 알고리즘 : BFS
// 시간 복잡도: O(행의 개수 * 열의 개수 * 방향 4)
// 풀이 방법: 상태를 2차원 좌표 + 현재 화살표 방향까지 고려한 3차원으로 설정하여 BFS 돌림

int arr[MAX+1][MAX+1];
typedef struct state{
    int r,c,dir;
} State;

int dr[5]= {0,0,0,1,-1}; // 1: 동 ,2: 서, 3: 남, 4: 북
int dc[5] = {0,1,-1,0,0}; // 1: 동 ,2: 서, 3: 남, 4: 북
int turnL[5]={0,3,4,2,1}; // 오른쪽으로의 다음 방향을 저장하는 배열
int turnR[5]={0,4,3,1,2}; // 왼쪽으로 돌때 다음 방향을 저장하는 배열

int main(void) {

    // Step1: 입력값 저장
    int R,C;
    cin >> R >> C;
    
    for (int i=1;i<=R;i++) {
        for(int j=1;j<=C;j++) {
            cin >> arr[i][j];
        }
    }
    State start,end;
    cin >> start.r >> start.c >> start.dir;
    cin>> end.r >> end.c >> end.dir;
    

    // Step 2: BFS 값 설정
    vector<vector<vector<int>>> dist(R+1,vector<vector<int>> (C+1, vector<int>(5,-1))); // 초기 거리값 0으로 설정
    queue<State> q;
    
    dist[start.r][start.c][start.dir]=0;
    q.push(start);
    
    // Step 3: BFS 기법 적용
    while(!q.empty()) {
        State cur = q.front();
        q.pop();

        if (cur.r==end.r && cur.c==end.c && cur.dir == end.dir){
            cout<<dist[cur.r][cur.c][cur.dir];
            break;
        }

        for(int i=1;i<=3;i++) { // Step 3-1: Go-K 방법
            int nr=cur.r+dr[cur.dir]*i;
            int nc=cur.c+dc[cur.dir]*i;

            if (nr<=0 || nr > R || nc <= 0 || nc > C || arr[nr][nc])
                break;
            
            if (dist[nr][nc][cur.dir]==-1){
                dist[nr][nc][cur.dir]=dist[cur.r][cur.c][cur.dir]+1;
                q.push({nr,nc,cur.dir});
            }
        }

        // Step 3-2: 오른쪽, 왼쪽으로 방향 전환
        int l_dir = turnL[cur.dir];
        int r_dir = turnR[cur.dir];

        if(dist[cur.r][cur.c][l_dir]==-1) {
            dist[cur.r][cur.c][l_dir]=dist[cur.r][cur.c][cur.dir]+1;
            q.push({cur.r,cur.c,l_dir});
        }

        if(dist[cur.r][cur.c][r_dir]==-1) {
            dist[cur.r][cur.c][r_dir]=dist[cur.r][cur.c][cur.dir]+1;
            q.push({cur.r,cur.c,r_dir});
        }

    }

    return 0;
 
    
}