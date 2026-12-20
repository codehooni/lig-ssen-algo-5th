// BOJ 1759 암호 만들기

// 1. 핵심 로직: 중복을 허용하지 않고 오름차순이어야 하는 조합을 구현
// 2. 선정 이유: 문제의 요구사항에 맞춰 핵심 로직을 구현
// 3. 시간 복잡도: 유효한 암호 후보마다 길이 L의 문자를 확인하고 출력하므로,
//                후보 처리 비용을 포함하면 O(L * C combination L)

#include <iostream>
#include <algorithm>

using namespace std;

int L, C;
char arr[20];
char ch[20];
bool vis[20];

// 맨땅에 헤딩 풀이법용 int 배열
int idx[20] = { 0 };

void Init()
{
    cin >> L >> C;
    for(int i = 0; i < C; i++) cin >> ch[i];
    sort(ch, ch + C);
    //for(int i = 0; i < C; i++) cout << ch[i];
}

bool IsM(int n)
{
    if(arr[n] == 'a' || arr[n] == 'e' || arr[n] == 'i' || arr[n] == 'o' || arr[n] == 'u')
        return true;
    else return false;
}

void Recur(int k, int j, int m, int cur)
{

    if(k >= L)
    {
        if(j >= 2 && m >= 1)
        {
            for(int i = 0; i < L; i++) cout << arr[i];
            cout << '\n';
        }
        return;
    }
    for(int i = cur; i < C; i++)
    {
        if(!vis[i])
        {
            arr[k] = ch[i];
            vis[i] = true;
            if(IsM(k)) Recur(k + 1, j, m + 1, i + 1);
            else Recur(k + 1, j + 1, m, i + 1);
            vis[i] = false;
        }
    }
}

// 옛날에 백트래킹 모르고 맨땅에 헤딩해서 푼 해법
void HeadingOnGround()
{
    //Init()
    cin >> L >> C;
    for(int i = 0; i < C; i++) cin >> ch[i];
    for(int i = 0; i < L; i++) idx[i] = L - i - 1;
    sort(ch, ch + C);
    bool carry = false;
    //핵심 로직 시작
    while(!carry)
    {
        int moumm = 0;
        int jaumm = 0;
        for(int i = 0; i < L; i++)
        {
            if(ch[idx[i]] == 'a' || ch[idx[i]] == 'e' || ch[idx[i]] == 'i' || ch[idx[i]] == 'o' || ch[idx[i]] == 'u')
            {
                moumm++;
            }
            else if(ch[idx[i]] >= 'a' && ch[idx[i]] <= 'z')
            {
                jaumm++;
            }
            else continue;
        }

        // 문자 출력
        if(jaumm >= 2 && moumm >= 1)
        {
            for(int i = L - 1; i >= 0; i--)
            {   //index 값에 따라 pw 출력
                cout << ch[idx[i]];
            }
            cout << '\n';
        }

        // // 테스트용 인덱스 출력
        // for(int i = 0; i < L; i++)
        // {   //index 값에 따라 ch 출력
        //     cout << idx[i] << ' ';
        // }
        // cout << '\n';
        
        idx[0]++;
        if(idx[0] > C - 1)
        {   //carry가 발생했을 때
            carry = true;
            idx[0] = C - 1;
            for(int i = 1; i < L; i++)
            {   //carry 처리
                if(idx[i] >= C - i - 1) continue;
                else
                {
                    carry = false;
                    idx[i]++;
                    for(int j = 0; j < i; j++)
                    {
                        idx[i - j - 1] = idx[i] + j + 1;
                    }
                    break;
                }
            }
        }
    }
}


int main()
{
    Init();
    //HeadingOnGround();
    Recur(0, 0, 0, 0);
    return 0;
}