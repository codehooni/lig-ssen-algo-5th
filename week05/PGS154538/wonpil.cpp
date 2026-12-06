#include <bits/stdc++.h>

using namespace std;

//핵심로직: BFS를 이용한 완전탐색 
//선택근거: BOJ9019문제를 풀고 바로 이어서 본 문제였는데 해당 백준문제와 매우 유사한 조건이라 판단하여서 선택하였습니다.
// 계속 테스트 케이스 하나에서만 통과를 하지 못해 그 부분을 오래 잡고 있었고
// 처음부터 정답이 입력되는 경우의 조건을 누락하고 있었다는 것을 확인하여 이를 수정했습니다.

int command[] = {0,1,2};

pair<int,int> process(pair<int,int> p, int com, int n){
    int cur = p.first;
    int cnt = p.second;
    
    if(com == 0 ){
        cur += n;
    }
    else if (com == 1){
        cur *= 2;
    }
    else if ( com == 2){
        cur *= 3;
    }
    pair<int,int> answer = {cur, ++cnt};
    return answer;
}

int BFS(int x, int y, int n){
    int number[1000002] = {0,};
    int cnt = 0;
    queue<pair<int,int>> q;
    q.push({x, cnt});
    number[x]++;
    
    while(!q.empty()){
        pair<int,int> cur = q.front();
        q.pop();
        if(cur.first == y) return cur.second;        
        for(int i = 0 ; i < 3; i++){
            pair<int,int> answer = process(cur, command[i], n);

            if(answer.first > y) continue;
            if(number[answer.first] > 0 ) continue;
            number[answer.first]++;
            q.push(answer);
        }
    }
    return -1;
}

int solution(int x, int y, int n) {
    int answer = BFS(x,y,n);
    return answer;
}