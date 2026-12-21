#include <iostream>
using namespace std;

// 접근 방식 : 객체 지향방식으로 로봇 움직임을 통제하는 클래스와 방 전체의 상태를 파악해서 지시하는 클래스를 생성.
// 자료 구조 : 좌표를 관리하기 위해 구조체를 사용. 방의 벽 위치와 청소 여부를 관리하기 위해 bool 배열 2개를 사용.
// 시간 복잡도 : O(N*M).

// 클래스 CleanRobot
// 아는 것 : 
// - 좌표와 방향값: Coordinate position, int direction
// 하는 것 : 
// - input() : 좌표와 방향값을 입력.
// - Coordinate current_cell() : 로봇의 현재 좌표 반환.
// - Coordinate front_cell() : 로봇의 전방 좌표 반환.
// - Coordinate right_cell() : 로봇의 우측 좌표 반환.
// - Coordinate back_cell() : 로봇의 뒤쪽 좌표 반환.
// - Coordinate left_cell() : 로봇의 좌측 좌표 반환.
// - turn_left() : 방향을 반시계방향 90도로 전환.
// - go_front() : 바라보는 방향으로 한 칸 전진.
// - go_back() : 바라보는 방향 기준으로 한 칸 후진. 

// 클래스 CleanAI
// 아는 것
// - CleanRobot 객체 1개.
// - N,M : 방의 유효 크기.
// - wall_in_room : 입력에서 주어진 벽의 위치가 저장된 50*50 크기의 bool 배열.
// - clean_check : 로봇이 청소 동작을 실행한 위치를 기록하는 50*50 크기의 bool 배열.
// 하는 것
// - input()
//: ①N, M 값을 갱신. ②보유한 로봇 객체에 input() 명령을 지시. ③N*M 크기의 입력값을 wall_in_room에 저장.
// - single_dirty_cell_checker(Coordinate cell)
//: 입력 좌표에 해당하는 칸에 벽이 없고(wall_in_room[cell.row][cell.col]==0) 아직 청소하지 않은 상태면(clean_check[cell.row][cell.col]==0) true.
// - nearby_dirty_cell_checker()
//: 로봇의 현재 좌표 주변 1칸이 하나라도 청소하지 않은 칸이면(해당 좌표가 벽이 아니고, 청소 기록이 없음.) true.
// - room_cleaning()
//: 문제에서 제시된 대로 재귀동작 실행.
// - clean_count()
//: 이 문제에서 구해야 할 값. 청소가 종료된 후 clean_check 배열로부터 청소 완료 칸의 개수를 카운트.

struct Coordinate{
    int row;
    int col;
};

class CleanRobot{
private:    
    Coordinate position;
    int direction;
    const int dr[4]={-1,0,1,0};
    const int dc[4]={0,1,0,-1};
public:    
    void input(){
        cin >> position.row >> position.col >> direction;
    }
    // 현 위치와 주변 한 칸의 좌표를 반환.
    Coordinate current_cell(){
        return {position.row,position.col};
    }
    Coordinate front_cell(){
        return {position.row+dr[direction],position.col+dc[direction]};
    }
    Coordinate right_cell(){
        return {position.row+dr[(direction+1)%4],position.col+dc[(direction+1)%4]};
    }
    Coordinate back_cell(){
        return {position.row+dr[(direction+2)%4],position.col+dc[(direction+2)%4]};
    }
    Coordinate left_cell(){
        return {position.row+dr[(direction+3)%4],position.col+dc[(direction+3)%4]};
    }

    // 좌회전, 직진, 후진 명령.
    void turn_left() {
        direction = (direction + 3) % 4;
    }
    void go_front() {
        position = front_cell();
    }
    void go_back() {
        position = back_cell();
    }
};

class CleanAI{
private:
    CleanRobot Robot1;
    int N,M;
    bool wall_in_room[50][50]={0};
    bool clean_check[50][50]={0};
public:    
    void input(){
        cin >> N >> M;
        Robot1.input();
        for (int i=0;i<N;i++){
            for (int j=0;j<M;j++){
                cin >> wall_in_room[i][j];
            }
        }
    }
    
    bool single_dirty_cell_checker(Coordinate cell){    // 입력한 좌표에 벽이 없으며, 아직 청소 상태가 아닌 경우 true 반환.
        return (wall_in_room[cell.row][cell.col]==0) && (clean_check[cell.row][cell.col]==0);
    }
    bool nearby_dirty_cell_checker(){   // 인접한 4칸 중 청소되지 않은 빈칸이 하나라도 존재하면 true.
        return single_dirty_cell_checker(Robot1.front_cell()) || single_dirty_cell_checker(Robot1.right_cell()) || single_dirty_cell_checker(Robot1.back_cell()) || single_dirty_cell_checker(Robot1.left_cell());
    }
    
    // 청소 실행 동작. 종료시까지 재귀 함수 실행.
    void room_cleaning(){
        // 1번 동작. 로봇의 현재 좌표에서 청소상태 처리.
        clean_check[Robot1.current_cell().row][Robot1.current_cell().col] = 1;
        
        // 3번 동작. 주변에 청소되지 않은 빈칸이 하나라도 있는 경우.
        if( nearby_dirty_cell_checker() ){
            Robot1.turn_left();
            if ( single_dirty_cell_checker(Robot1.front_cell()) ){
                Robot1.go_front();
            }
            room_cleaning();
        }
        // 2번 동작. 주변 4칸에 청소되지 않은 빈칸이 없는 경우.
        else{
            // 후진 가능 시(뒤의 칸이 벽이 아닐 시) 후진 후 1번 동작부터 반복.
            if (wall_in_room[Robot1.back_cell().row][Robot1.back_cell().col]==0){
                Robot1.go_back();
                room_cleaning();
            }else{
                return;    // 후진 불가 시 청소를 종료.
            }
        }   
    }
    
    int clean_count(){
        int answer=0;
        for (int i=0;i<N;i++){
            for (int j=0;j<M;j++){
                answer+=clean_check[i][j];
            }
        }
        return answer;
    }
};

int main(){
    cin.tie(nullptr);
    
    CleanAI clean_ai;
    
    clean_ai.input();
    clean_ai.room_cleaning();
    cout << clean_ai.clean_count();
    
    return 0;
}