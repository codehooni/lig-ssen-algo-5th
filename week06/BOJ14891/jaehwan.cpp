// BOJ 14891 톱니바퀴

// 1. 핵심 로직: 현재 톱니바퀴에 인접한 톱니바퀴를 조사하여 극성이 다르면 큐에 넣는 식으로 BFS 돌림.
// 2. 선정 이유: 그냥 구현하는 것 보단 로직이 간단해질 것 같아서 선정
// 3. 시간복잡도: O(K)

// 시도 중인 코드이므로 정답이 아닙니다.

#include <iostream>
#include <filesystem>
#include <algorithm>
#include <climits>
#include <queue>
#include <vector>

#define NUM first
#define FLAG second

using namespace std;

int topni[5 + 1];
int K;
bool vis[5 + 1];
int dx[2] = { -1, 1 };  //왼쪽, 오른쪽

int Bin(int n)
{
    int k = 1;
    int answer = 0;
    for(int i = 0; i < 8; i++)
    {
        answer += (n % 10) * k;
        n /= 10; k *= 2;
    }
    return answer;
}

void Init()
{
    for(int i = 1; i <= 4; i++)
    {
        int temp;
        cin >> temp;
        topni[i] = Bin(temp);
    }
}

void arr_print()
{
    for(int i = 1; i <= 4; i++)
    {
        int temp = topni[i];
        int k = 1;
        int answer = 0;
        for(int i = 0; i < 8; i++)
        {
            answer += (temp % 2) * k;
            temp /= 2; k *= 10;
        }
        temp = answer;
        cout << temp << endl;
    }
}

int file_check()
{
    freopen("input.txt", "r", stdin);
    cout << filesystem::current_path() << '\n';
    if (freopen("input.txt", "r", stdin) == nullptr) 
    {
        cerr << "input.txt를 열 수 없습니다.\n";
        return 1;
    }
    return 0;
}

void CW(int num)
{
    int temp = topni[num] & 1;
    topni[num] >>= 1;
    topni[num] |= (temp << 7);
}

void CCW(int num)
{
    int temp = (topni[num] & 0b10000000) > 0;
    topni[num] <<= 1;
    topni[num] &= 0b011111111;
    topni[num] |= temp;
}

void Rotate(int num, int flag)
{
    for(int i = 1; i <= 4; i++) vis[i] = false;
    queue<pair<int,int>> q;
    q.push({num, flag});
    while(!q.empty())
    {
        pair<int, int> cur = q.front(); q.pop();
        vis[cur.NUM] = true;
        for(int i = 0; i < 2; i++)
        {
            int nx = cur.NUM + dx[i];
            if(nx < 1 || nx > 4 || vis[nx]) continue;
            if(i)
            {   //왼쪽 톱니바퀴 극성 비교 및 다르면 큐에 넣음
                if((topni[nx] & 0b00000010) ^ (topni[cur.NUM] & 0b00000010))
                    q.push({nx, -cur.FLAG});
                else continue;
            }
            else
            {   //오른쪽 톱니바퀴 극성 비교 및 다르면 큐에 넣음
                if((topni[nx] & 0b00100000) ^ (topni[cur.NUM] & 0b00100000))
                    q.push({nx, -cur.FLAG});
                else continue;
            }
        }
        if(cur.FLAG > 0) CW(cur.NUM);
        else CCW(cur.NUM);
    }
}

void PrintScore()
{
    int temp = 1;
    int sum = 0;
    for(int i = 1; i <= 4; i++)
    {
        if(topni[i] & 0b10000000) sum += temp;
        temp *= 2;
        //cout << "current sum : " << sum << endl;
    }
    cout << sum;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    //file_check();
    Init();
    cout << endl << endl;
    arr_print();
    cin >> K;
    for(int i = 0; i < K; i++)
    {
        int num, flag;
        cin >> num >> flag;
        Rotate(num, flag);
    }
    cout << endl << endl;
    arr_print();
    PrintScore();
    return 0;
}