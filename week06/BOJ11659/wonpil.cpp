#include <iostream>

using namespace std;
int number[100002];
int N, M;
/*
1 <= N <= 100,000
1 <= M <= 100,000
N : 수의 개수 
M : 합을 구해야 하는 횟수

핵심 로직: 데이터를 입력받을 때 구간합을 미리 구해놔서 O(N)의 시간복잡도로 답을 구하기
선택 근거: 이중반복문을 사용하게 되면 연산량이 최대 10,000,000,000 이므로 시간안에 계산 불가하기 때문 

겪었던 문제: 최악의 경우에도 시간복잡도는 O(N+M)이기 때문에 연산은 아무리 많아도 200,000 번이기 때문에 1초 이내로 실행이 될 줄 알았는데
           시간초과가 발생했습니다.. 이 후 설마하는 마음에 main 함수의 첫 두줄을 추가했고 시간초과 문제가 해결 되는 것을 확인했습니다.
           항상 입,출력에서 발생하는 시간을 줄이기 위해 저 두줄을 작성하라는 것을 듣긴했는데 실제 겪어보니 당황스럽네요..
*/

void input_data(){
    int cur, sum = 0;
    cin >> N >> M;
    for(int i = 1; i <= N; i++){
        cin >> cur;
        sum += cur;
        number[i] = sum;
    }
}

void print_data(int i, int j){
    cout << number[j] - number[i-1] << '\n';
}

int main(void){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int x,y;
    input_data();
    for(int i = 0; i < M; i++){
        cin >> x >> y;
        print_data(x, y);
    }
}