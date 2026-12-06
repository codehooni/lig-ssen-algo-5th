// BOJ 1726 로봇
// 답지를 보고 학습중입니다.

#include <iostream>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;


// 좌표와 방향 정보를 담음
struct Info{
    int x;
    int y;
    int dir;
};


// 동 서 남 북
int dx[] = {0,0,0,1,-1};
int dy[] = {0,1,-1,0,0};
int N,M;
int map[101][101] = {0,};

// 방문확인 좌표
bool visited[101][101][5] = {false,};
Info sPoint; // 출발 좌표
Info ePoint; // 도착 좌표

// 왼쪽 혹은 오른쪽으로 방향을 돌리는 코드
int setDirect(int dir, char c){
    // 각 회전에 따라 매핑
    switch(c){
        case 'R':
        if(dir == 1) return 3;
        else if(dir == 2) return 4;
        else if(dir == 3) return 2;
        else if(dir == 4) return 1;

        case 'L':
        if(dir == 1) return 4;
        else if(dir == 2) return 3;
        else if(dir == 3) return 1;
        else if(dir == 4) return 2;
    }
    return -1;
}


int bfs(){

    queue<pair<Info,int>> q; // 큐에는 방향 정보와 횟수 정보가 들어가있음
    q.push({sPoint,0});
    visited[sPoint.x][sPoint.y][sPoint.dir] = true;


    while(!q.empty()){
        int x = q.front().first.x;
        int y = q.front().first.y;
        int dir = q.front().first.dir;
        int count = q.front().second;
        q.pop();

        // 도착좌표와 방향과 좌표가 같아지면 횟수 반환하고 종료
        if(x == ePoint.x && y == ePoint.y 
        && dir == ePoint.dir) return count;

        // 1 ~ 3칸 이동하기
        for(int i = 1; i <= 3; i++){
            int nx = x + dx[dir] * i;
            int ny = y + dy[dir] * i;

            // 맵을 벗어나거나, 벽을 만난다면 해당 이동 종료
            if(nx < 1 || ny < 1 || nx > N 
            || ny > M || map[nx][ny] == 1) break;

            // 이미 이동했던 좌표였으면 continue
            if(visited[nx][ny][dir]) continue;
            visited[nx][ny][dir] = true;
            Info tmp = {nx,ny,dir};
            q.push({tmp,count+1}); // 이동이므로 +1
        }

        // 회전
        int ldir = setDirect(dir,'L');
        int rdir = setDirect(dir,'R');
        
        // 왼쪽 회전
        if(!visited[x][y][ldir]){
            visited[x][y][ldir] = true;
            Info tmp = {x,y,ldir};
            q.push({tmp,count+1});
        }

        // 오른쪽 회전
        if(!visited[x][y][rdir]){
            visited[x][y][rdir] = true;
            Info tmp = {x,y,rdir};
            q.push({tmp,count+1});
        }
    }
    return -1;
}
int main(){
    cin.tie(0); cout.tie(0); ios::sync_with_stdio(false);
    cin >> N >> M;
    for(int i = 1; i <= N; i++)
        for(int j = 1; j <= M; j++) cin >> map[i][j];
    
    int x,y,dir;
    cin >> x >> y >> dir;
    sPoint = {x,y,dir};
    cin >> x >> y >> dir;
    ePoint = {x,y,dir};


    cout << bfs();

}