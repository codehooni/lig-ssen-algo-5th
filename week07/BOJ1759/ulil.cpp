#include <bits/stdc++.h>
using namespace std;
//1. 핵심 로직: 입력받은 글자 C개를 먼저 알파벳 순으로 정렬한다.
//              pSWD(depth, start)는 암호의 depth번 칸 하나를 채우는 함수로, start번 글자부터 끝까지 하나씩 그 칸에 놓고
//              다음 칸은 방금 고른 글자 바로 뒤(i + 1)부터 고르도록 넘긴다.
//              L개를 다 고르면(depth == L) 모음(a, e, i, o, u)과 자음 개수를 세고,
//              모음이 1개 이상이고 자음이 2개 이상이면 그 암호를 출력한다.
//2. 선택 근거: 암호는 서로 다른 글자 L개를 고르고 알파벳 순으로 놓은 것이라, 고르는 순서는 상관없는 조합 문제다.
//              다음 칸을 항상 방금 고른 글자 뒤부터 고르면, 같은 글자를 다시 고르지 않고 ac와 ca 같은 중복도 생기지 않아서 visited가 필요 없다.
//              입력을 미리 정렬해 두면 앞에서 뒤로만 고르기 때문에 암호가 자동으로 알파벳 순이 되고, 출력 순서도 사전 순이 된다.
//              C가 최대 15라 가능한 조합은 최대 15C7 = 6,435개뿐이어서 전부 만들어 보고 조건을 검사해도 충분히 빠르다.
//3. 시간 복잡도: O(C개 중 L개를 고르는 조합 수 * L) (조합마다 L개 글자의 모음, 자음을 셈)

char ch[15];
char arr[15];
int L, C;

void pSWD(int depth, int start){
    if(depth == L){
        int cnt_v = 0;
        int cnt_c = 0;
        for(int i = 0; i < L; i++){
            char c = arr[i];
            if(c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') cnt_v++;
            else cnt_c++;
        }
        if(cnt_v >= 1 && cnt_c >= 2){
            for(int i = 0; i < L; i++) cout << arr[i];
            cout << endl;
        }
        return;
    }
    for(int i = start; i < C; i++){
        arr[depth] = ch[i];
        pSWD(depth + 1, i + 1);
    }
}
int main(void){
    cin >> L >> C;
    for(int i = 0; i < C; i++) cin >> ch[i];
    sort(ch, ch + C);
    pSWD(0, 0);
    return 0;
}
