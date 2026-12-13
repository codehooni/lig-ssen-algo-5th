#include <iostream>

using namespace std;
int K;
int check[5];
/*
1 <= K <= 100
N극 : 0 
S극 : 1

시계방향 : 1 
반시계방향 : -1
톱니바퀴의 상태: 12시방향부터 시계방향으로 주어짐
*/

struct Node{
    int state;
    Node* prev;
    Node* next;
};

Node wheel, wheel_1, wheel_2, wheel_3, wheel_4; 
Node* arr[] = {&wheel, &wheel_1, &wheel_2, &wheel_3, &wheel_4}; 

void input_data(){
    int state;
    for(int i = 1 ; i <5; i++){

        if(i == 1){
            cin >> state;
            wheel_1.state = state;
            wheel_1.prev = nullptr;
            wheel_1.next = &wheel_2;        
        }
        else if(i == 2){
            cin >> state;
            wheel_2.state = state;
            wheel_2.prev = &wheel_1;
            wheel_2.next = &wheel_3;       
        }
        else if(i == 3){
            cin >> state;
            wheel_3.state = state;
            wheel_3.prev = &wheel_2;
            wheel_3.next = &wheel_4;       
        }
        else {
            cin >> state;
            wheel_4.state = state;
            wheel_4.prev = &wheel_3;
            wheel_4.next = nullptr;       
        }
        
    }
    cin >> K;
}

void rotate_clock(int& state){
    state = (state / 10) + (state % 10) * 10000000;
    
}

void rotate_clockwise(int& state){

    state = (state / 10000000) + (state % 10000000) * 10;

}

void rotation(Node* n, int dir, int num){
    if(check[num]) return;
    
    int pole;
    if(dir == 1){
        rotate_clock(n->state);
        pole = n->state;
        check[num] = 1;
        if(n->prev != nullptr && (pole % 100 / 10 != n->prev->state / 100000)) rotation(n->prev, -1 , num - 1 );
        if(n->next != nullptr && (pole / 100000  != n->next->state % 100 >= 10)) rotation(n->next, -1 , num + 1 );       
    }
    else{
        rotate_clockwise(n->state);
        pole = n->state;
        check[num] = 1;
        if(n->prev != nullptr && (pole % 100 / 10 != n->prev->state / 100000)) rotation(n->prev, 1 , num - 1 );
        if(n->next != nullptr && (pole / 100000  != n->next->state % 100 >= 10)) rotation(n->next, 1 , num + 1 );       
    }

}

void cal_result(){
    cout << wheel_1.state / 10000000 << " " << wheel_2.state / 10000000 << " " << wheel_3.state / 10000000 << " " << wheel_4.state / 10000000 << '\n';
    int result = (wheel_1.state / 10000000) + (wheel_2.state / 10000000) * 2 + (wheel_3.state / 10000000) * 4 + (wheel_4.state / 10000000) * 8;
    cout << result <<'\n';
}




int main(void){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int num, dir;
    input_data();
    while(K--){
        cin >> num >> dir;
        rotation((arr[num]), dir, num);
        fill(check, check+5, 0);
    }
    cal_result();

}
