#include <iostream>
#include <cstring>
#include <queue>
using namespace std;

// 접근 방법 : 로봇의 상태(위치 좌표와 방향)를 구조체로 관리하고, 5가지 명령 이행 후의 상태를 탐색하며 BFS 수행. 
// 자료구조 선택 이유
// 1.구조체 : 로봇의 좌표와 방향 상태를 함께 관리하기 위해 생성.
// 2.큐 : 각 명령 이행 후의 로봇 상태를 탐색하기 위해 큐 사용.
// 3.배열 : 공장의 최대 크기는 100*100이고 방향은 4종류로 한정되므로
//    좌표와 방향을 인덱스로 사용하며 장애물 여부 및 방문 여부 관리.
// 시간 복잡도 : O(M*N)

bool maze[102][102];    // +1의 외곽을 설정하여 경계값 검사 불필요.
bool visited[102][102][4]; // 좌표 및 방향별 방문 여부 기록.

//방향벡터 동서남북 : 0(0,+1) 1(0,-1) 2(+1,0) 3(-1,0)
const int dr[4] = {0,0,1,-1};
const int dc[4] = {1,-1,0,0};

// 로봇 상태 저장용 구조체
struct robot_state {
    int row;
    int col;
    int direction;
};
robot_state first_state, last_state;
// 큐 탐색용 구조체
struct search_info {
    robot_state s;
    int count;
};

// 입력 단계에서 공장의 (1,1) 지점은 maze[1][1], (100,100)지점은 maze[100][100]에 저장되도록 설정.
void input(){
    memset(maze,1,sizeof(maze));    // 외곽 포함 maze를 1로 초기화.
    int M, N;
    cin >> M >> N;
    for (int i=1;i<=M;i++){
        for (int j=1;j<=N;j++){
            cin >> maze[i][j];
        }
    }
    cin >> first_state.row >> first_state.col >> first_state.direction;
    cin >> last_state.row >> last_state.col >> last_state.direction;
    // 로봇의 출발/도착 좌표가 maze 외곽 내에 배치되며 동서남북 index가 (0,1,2,3)으로 사용되도록 조정.
    // 출발지 입력(4,2,3)→robot_state{4,2,2}, 도착지 입력(2,4,1)→robot_state{2,4,0}
    first_state = {first_state.row, first_state.col, first_state.direction - 1};
    last_state = {last_state.row, last_state.col, last_state.direction - 1};
}

int turn_left(int a){
    switch(a){
        case 0:
            return 3;
        case 1:
            return 2;
        case 2:
            return 0;
        case 3:
            return 1;
        default:
            return -1;
    }
}

int turn_right(int b) {
    switch (b) {
        case 0:
            return 2;
        case 1:
            return 3;
        case 2:
            return 1;
        case 3:
            return 0;
        default:
            return -1;
    }
}

int BFS(robot_state A,robot_state B){
    queue<search_info> q;

    q.push({A,0});
    visited[A.row][A.col][A.direction] = 1;

    while (!q.empty()){
        search_info P = q.front();
        //큐의 맨 앞이 원하는 robot_state이면 탐색 종료.
        if ( P.s.row==B.row && P.s.col==B.col && P.s.direction==B.direction){
            return P.count;
            break;
        }
        // 5가지 명령 실행하고 각 상태가 미방문일 경우 큐에 삽입.
        // 좌회전
        robot_state state_left = {P.s.row,P.s.col,turn_left(P.s.direction)};
        if (visited[state_left.row][state_left.col][state_left.direction]==0){
            q.push({state_left, P.count + 1});
            visited[state_left.row][state_left.col][state_left.direction] = 1;
        }
        //우회전
        robot_state state_right = {P.s.row, P.s.col, turn_right(P.s.direction)};
        if (visited[state_right.row][state_right.col][state_right.direction]==0){
            q.push({state_right, P.count + 1});
            visited[state_right.row][state_right.col][state_right.direction] = 1;
        }
        // 직진 명령은 for문을 사용해 1칸 앞,2칸 앞, 3칸 앞을 순서대로 검사. 진입 불가시 break.
        for (int k=1;k<=3;k++){
            robot_state direct_state = {P.s.row+k*dr[P.s.direction],P.s.col+k*dc[P.s.direction],P.s.direction};
            if (maze[direct_state.row][direct_state.col]==1){
                break;
            }
            if (visited[direct_state.row][direct_state.col][direct_state.direction] == 0) {
                q.push({direct_state, P.count + 1});
                visited[direct_state.row][direct_state.col][direct_state.direction] = 1;
            }
        }
        q.pop();
    }
    return -1;
}

int main(){
    input();
    cout << BFS(first_state,last_state);
    return 0;
}