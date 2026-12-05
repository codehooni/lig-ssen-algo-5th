#include <iostream>
#include <fstream>
#include <queue>

using namespace std;

/*
 1. 핵심 로직 : BFS에 사용한 명령어와 계산된 값을 누적해서 풀었다.
 2. 선택 근거
    1) 알고리즘 : 최소의 명령어를 구하는 것이므로 BFS를 떠올렸고, 계산을 뭘했는지를 알아야 하기 때문에 상태도 큐에 저장해야 함을 알았다.
    2) 자료구조 : BFS를 구현하기 위해 queue를 사용했고, L과 R을 구현하기 위해 deque를 사용하였으나, 시간 초과로 문제가 곱, 나눗셈 연산으로 바꿨다.
 3. 시간 복잡도 : O(T * V * L) -> T: 테스트 케이스 수 V: 상태 수 = 10,000 (0 ~ 9999) L: 경로 문자열의 최대 길이 (BFS 최단거리)
*/

/*
1. 4개의 명령어 DSLR
2. 레지스터 하나 있음
3. 저장된 n을 0 ~ 10000미만의 십진수 저장 가능
D -> n을 두 배, 10000이상 -> 10000으로 나눈 나머지
S -> n에서 1을 뺀 결과 n-1을 레지스터에 저장
L -> 각 자릿수를 왼편으로 회전 말이 이상한데, 그냥 가장 큰 자리를 가장 작은 자리로 가져가는 듯
R -> 그냥 가장 작은 자리를 가장 큰 자리로 가져가는 듯 ->  십진자리 수 전제이므로 시프팅 불가

A를 B로 바꾸는 최소한의 명령어

n의 자릿수로 0이 포함되는 경우에 주의해야한다!! 아예 숫자가 달라져버리기 떄문에

시간 초과가 나네..
1. 방문 순서
2. deque 사용
3. string 복사
*/

queue<pair<int, int>> test_case;
char arr[5] = "DSLR"; // 함수 포인터의 인덱스와 문자를 매핑하기 위한 문자열

// D 명령어
int CalD(int num)
{
    num *= 2;
    num %= 10000;
    return num;
}

// S 명령어
int CalS(int num)
{
    if (num) num -= 1;
    else num = 9999;
    return num;
}

// L 명령어
int CalL(int num)
{
    int temp = (num % 1000) * 10 + num / 1000;
    return temp;
}

// R 명령어
int CalR(int num)
{
    int temp = (num / 10) + (num % 10) * 1000;
    return temp;
}

void InputData(void)
{
    int T;

    cin >> T;

    for (int i = 0; i < T; ++i)
    {
        int start, target;
        cin >> start >> target;
        test_case.push({start, target});
    }
}

// 함수 포인터 배열
int (*fptr[4])(int num) = {CalD, CalS, CalL, CalR};

vector<string> Bfs(queue<pair<int, int>> test)
{
    vector<string> ans;
    while(!test.empty())
    {
        bool visited[10001] = { 0 };
        int target = test.front().second;

        queue<pair<int, string>> q;
        string temp;
        q.push({test.front().first, temp});
        visited[test.front().first] = true;
        test.pop();

        while (!q.empty())
        {
            int curr_val = q.front().first;
            string curr_path = q.front().second;
            q.pop();

            // visited[curr_val] = true; // 원래 꺼낼 때 방문 처리하고 있었음.

            if (curr_val == target)
            {
                ans.push_back(curr_path);
                break;
            }

            for (int i = 0; i < 4; ++i)
            {
                int next_val = fptr[i](curr_val);
                if (visited[next_val]) continue;
                string next_path = curr_path + arr[i]; // 지금까지의 명령어 누적
                q.push({next_val, next_path});
                visited[next_val] = true; // 여기서 방문처리하는 것으로 바꿈 -> 시간 복잡도를 줄이기 위해
            }
        }
    }
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(NULL);

    // static ifstream fin("input.txt");
    // cin.rdbuf(fin.rdbuf());

    InputData();
    vector<string> answer = Bfs(test_case);

    for(auto ans:answer)
    {
        cout << ans << '\n';
    }

    return 0;
}