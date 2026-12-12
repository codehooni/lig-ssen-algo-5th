#include <iostream>
#include <bitset>
using namespace std;

// 접근 방식 : 개별 톱니바퀴를 Gear 객체로 정의, 4개 톱니바퀴의 상호작용을 GearSystem 객체에서 관리.
// 시간 복잡도 : O(K).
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