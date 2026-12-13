#include <iostream>
#include <bitset>
using namespace std;

// 접근 방식 : 개별 톱니바퀴를 Gear 객체로 정의, 4개 톱니바퀴의 상호작용을 GearSystem 객체에서 관리.
// class Gear
// - 보유 자료 : 8자리 비트 gear_bit
// - 보유 기능 : 8자리 비트값 저장 명령(input), 바퀴의 위/왼쪽/오른쪽 비트 반환 명령 (top/left/right)
//              바퀴 회전 명령( rotate(direction) )
// class GearSystem
// - 보유 자료 : 크기 4의 Gear 배열 gear_array.
// - 보유 기능 : 4개의 비트값 저장 명령 (input)
//               회전해야 할 바퀴와 방향(no,dir)이 주어질 때 전체 톱니바퀴의 회전 방향 배열을 생성하는 기능.
//               생성한 회전 방향 배열을 각 바퀴에 적용시켜 회전 명령을 내리는 기능. rotate(no,dir)
//               4개의 톱니바퀴 상태로부터 점수를 계산하는 기능. (score)
// 
// 시간 복잡도 : O(K). K : 회전 명령의 개수.
// 자료 구조 :
// - bitset<8> : Gear.gear_bit
// - Gear[4] : GearSystem.gear_array
// - int[4] : rotate_array

class Gear{
private:
    bitset<8> gear_bit;
public:
    void input(){
        cin >> gear_bit;
    }
    
    int top(){return gear_bit[7];}
    int left(){return gear_bit[1];}
    int right(){return gear_bit[5];}
    
    void rotate(int direction){
        switch(direction){
            case 1: gear_bit = (gear_bit >>1) | (gear_bit <<7); break;
            case -1: gear_bit = (gear_bit >>7) | (gear_bit <<1); break;
            default: gear_bit = gear_bit; break;
        }
    }
};

class GearSystem{
private:
    Gear gear_array[4];
public:
    void input(){
        for (int i=0;i<4;i++){
            gear_array[i].input();
        }
    }
    
    void rotate(int no,int dir){
        // 입력에 따라 결정되는 전체 회전방향 배열 생성.
        int rotate_array[4]={0};
        int input_index=no-1;
        rotate_array[input_index]=dir;
        
        // 입력 지점 좌측 3개에 전파. 기준점에서 좌측으로 진행하며 갱신 진행.
        // 톱니바퀴가 인덱스를 벗어나 있거나 우측 톱니바퀴와 미연결 상태(비트값이 동일)면 break;
        for (int i=input_index-1;0<=i;i--){
            if(gear_array[i].right()==gear_array[i+1].left()){
                break;
            }
            rotate_array[i]=-rotate_array[i+1];
        }
        
        // 입력 지점 우측 3개에 전파. 기준점에서 우측으로 진행하며 갱신 진행.
        // 톱니바퀴가 인덱스를 벗어나 있거나 좌측 톱니바퀴와 미연결 상태(비트값이 동일)면 break;
        for (int i=input_index+1;i<=3;i++){
            if(gear_array[i].left()==gear_array[i-1].right()){
                break;
            }
            rotate_array[i]=-rotate_array[i-1];
        }
        
        // 작성한 회전방향 배열의 값을 적용하며 4개 톱니바퀴를 회전.
        for (int k=0;k<4;k++){
            gear_array[k].rotate(rotate_array[k]);
        }  
    }
    
    int score(){
        int answer=0;
        if (gear_array[0].top()==1){answer+=1;}
        if (gear_array[1].top()==1){answer+=2;}
        if (gear_array[2].top()==1){answer+=4;}
        if (gear_array[3].top()==1){answer+=8;}
        return answer;
    }
};

int main(){
    cin.tie(nullptr);
    
    GearSystem GearSystem1;
    GearSystem1.input();
    
    int K;
    cin >> K;
    
    int no,dir;
    for (int j=0;j<K;j++){
        cin >> no >> dir;
        GearSystem1.rotate(no,dir);
    }
    
    cout << GearSystem1.score();
    
    return 0;
}