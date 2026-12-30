#include <string>
#include <vector>
#include <algorithm>

using namespace std;

/*

핵심 로직
파일명에서 숫자가 나오기 전까지가 HEAD라 대문자는 소문자로 바꿔서 naming에 넣었다.
숫자가 나오면 최대 5자리까지 읽어서 number에 넣었다.
Server의 < 연산자를 오버로딩해서 naming, number, index 순으로 비교하고
정렬이 끝나면 원래 파일명인 originName을 answer에 넣어줬다.

선택 근거
img10이랑 img2를 문자열로 비교하면 1이 2보다 작아서 img10이 먼저 나온다.
숫자 부분만 따로 정수로 만들어주면 img2가 먼저 나오고 02랑 2도 같은 값으로 비교할 수 있다.
IMG02.png랑 img2.jpg는 HEAD랑 NUMBER가 둘 다 같으니 입력받은 순서대로 나와야 한다.
그래서 TAIL은 따로 나누지 않고 처음에 몇 번째로 들어왔는지 index에 저장해뒀다.

시간 복잡도
파일이 N개이고 파일명의 최대 길이가 L이면 파일명을 나누는 데 O(N * L)이 걸린다.
정렬할 때마다 HEAD를 최대 L글자까지 비교하니 전체 O(N * L * log N)이다.

AI 활용
글 정리에 도움을 받았다.

*/

class Server
{
private:
    string naming;
    int number;
    string originName;
    int index;

public:
    Server(string &file, int idx) : number(0), originName(file), index(idx)
    {

        int i = 0;
        // HEAD 부분은 tolower가 기억이 안 나서 직접 구현했음
        while (i < file.size() && !isdigit(file[i]))
        {
            char c = file[i];

            if (c >= 'A' && c <= 'Z')
            {
                c = ('a' - 'A') + c;
            }

            naming += c;
            i++;
        }
        int cnt = 0;
        while (i < file.size() && isdigit(file[i]) && cnt < 5)
        {
            number = number * 10 + (file[i] - '0');
            i++;
            cnt++;
        }
    }

    const string &getOriginName()
    {
        return originName;
    }

    // 연산자 오버로딩 문법 보면서 구현
    bool operator<(const Server &other) const
    {

        if (naming != other.naming)
            return naming < other.naming;

        if (number != other.number)
            return number < other.number;

        return index < other.index;
    }
};

vector<string> solution(vector<string> files)
{
    vector<string> answer;
    vector<Server> server;

    for (int i = 0; i < files.size(); i++)
    {
        // 임시 객체를 따로 만들지 않고 넣는 방법이 없나 찾아봄
        // emplace_back에 생성자 인자를 넘기면 벡터 안에서 바로 객체를 만들어 준다고 한다!
        server.emplace_back(files[i], i);
    }

    sort(server.begin(), server.end());

    for (auto &s : server)
    {
        answer.push_back(s.getOriginName());
    }

    return answer;
}
