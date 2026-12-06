// BOJ 9019 DSLR
// 답지를 보고 학습했습니다.

// 1. 핵심 로직: 0~9999숫자 하나마다 4개의 간선(방향성 있는)이 있는 그래프를 BFS 한다는 로직을 구현
// 2. 선정 이유: -
/*
3. 시간 복잡도 : 각 정점을 한 번씩만 방문하니 O(N)
*/

#include<iostream>
#include<cstring>
#include<string>
#include<queue>

#define endl "\n"
#define MAX 10000
using namespace std;

int Start, End;
bool Visit[MAX];

void Initialize()
{
    memset(Visit, false, sizeof(Visit));
}

void Input()
{
    cin >> Start >> End;
}

string BFS(int a)
{
    queue<pair<int, string>> Q;
    Q.push(make_pair(a, ""));
    Visit[a] = true;

    while (Q.empty() == 0)
    {
        int x = Q.front().first;
        string s = Q.front().second;
        Q.pop();

        if (x == End) return s;

        int nx = x * 2;
        if (nx > 9999) nx = nx % 10000;
        if (Visit[nx] == false)
        {
            Visit[nx] = true;
            Q.push(make_pair(nx, s + "D"));
        }

        nx = x - 1;
        if (nx < 0) nx = 9999;
        if (Visit[nx] == false)
        {
            Visit[nx] = true;
            Q.push(make_pair(nx, s + "S"));
        }

        nx = (x % 1000) * 10 + (x / 1000);
        if (Visit[nx] == false)
        {
            Visit[nx] = true;
            Q.push(make_pair(nx, s + "L"));
        }

        nx = (x % 10) * 1000 + (x / 10);
        if (Visit[nx] == false)
        {
            Visit[nx] = true;
            Q.push(make_pair(nx, s + "R"));
        }
    }

    return "";
}

void Solution()
{
    string R = BFS(Start);
    cout << R << endl;
}

void Solve()
{
    int Tc;
    cin >> Tc;

    for (int T = 1; T <= Tc; T++)
    {
        Initialize();
        Input();
        Solution();
    }
}

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    //freopen("Input.txt", "r", stdin);
    Solve();

    return 0;
}
