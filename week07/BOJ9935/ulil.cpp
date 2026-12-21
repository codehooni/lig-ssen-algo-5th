#include <bits/stdc++.h>
using namespace std;
//1. 핵심 로직: 문자열 s의 글자를 앞에서부터 하나씩 결과 문자열 answer 뒤에 붙인다.
//              붙일 때마다 answer의 길이가 폭발 문자열 길이 b 이상이고, 맨 뒤 b글자가 폭발 문자열과 같으면 그 b글자를 지운다.
//              맨 뒤 b글자의 시작 위치는 answer.size() - b로 구하고, substr로 꺼내 비교한 뒤 erase로 지운다.
//              다 끝났을 때 answer가 비어 있으면 FRULA를, 아니면 answer를 출력한다.
//2. 선택 근거: 폭발 문자열은 글자 하나가 아니라 이어진 덩어리라서, 글자를 하나씩 빼는 방식으로는 풀 수 없다.
//              하나가 터지면 양옆이 붙어서 새 폭발 문자열이 생길 수 있는데, 터질 때마다 처음부터 다시 찾으면 문자열이 최대 100만 자라 시간 초과가 난다.
//              새 폭발 문자열은 항상 방금 붙인 글자로 끝나므로, 글자를 붙일 때마다 맨 뒤만 확인하면 연쇄 폭발까지 모두 처리된다.
//              지우고 남은 부분은 이미 전에 검사를 통과한 상태라 다시 확인할 필요가 없다.
//              각 글자는 한 번 붙고 많아야 한 번 지워지므로 스택처럼 빠르게 동작한다.
//3. 시간 복잡도: O(N * B) (N = 문자열 길이, B = 폭발 문자열 길이. 글자마다 맨 뒤 B글자를 비교)

int main(void){
    string s, bomb;
    cin >> s >> bomb;

    string answer = "";
    int b = bomb.size();

    for(char c : s){
        answer += c;
        if(answer.size() >= b && answer.substr(answer.size() - b) == bomb){
            answer.erase(answer.size() - b);
        }
    }

    if(answer.empty()) cout << "FRULA\n";
    else cout << answer << "\n";
    return 0;
}
