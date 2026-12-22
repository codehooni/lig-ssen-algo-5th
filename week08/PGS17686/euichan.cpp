#include <string>
#include <vector>
#include <cctype>
#include <algorithm>

using namespace std;

/*
 1. 핵심 로직 : 입력 받은 파일명의 head, number, 그리고 들어온 순서(index)를 구조체에 저장해서 정렬한다. 그렇게 정렬된 index를 이용해 answer 벡터를 채운다.
 2. 선택 근거
    1) 알고리즘
        a. sort -> 여러 기준에 따라 파일 명을 정렬해야 하므로
    2) 자료구조
        a. 구조체 -> 구조체의 요소의 우선순위를 가지고 비교를 진행하기 위함
 3. 시간 복잡도 : O(N * L * log N) (N: 파일 개수, L: 파일명 최대 길이)
*/

/*
1. 이름 순 정렬 -> 보기 불편
2. 단순한 문자 코드 순이 아닌, 파일명에 포함된 숫자를 반영한 정렬 기능
3. 파일명 100글자 이내
4. 영문 대소문자, 숫자, 공백, 마침표, 빼기
5. 파일명은 명문자로 시작
6. HEAD -> 숫자가 아닌 문자
    1) 대소문자 구분 x
    2) 숫자순 정렬
    3) 둘 다 같으면 입력에 주어진 순서 유지! -> 몇 번째 들어왔는지 인덱스를 저장할까
7. NUMBER -> 다섯 글자 사이의 연속된 숫자, 앞에 0이 올 수도 있음. 무조건 하나 이상
8. TAIL -> 나머지 부분, 숫자가 다시 나타날 수도 있고, 없을 수도 있음

입력
1. files (1000개 이하의 파일명을 포함하는 문자열 배열) 100*1000 = 100,000
2. 영문명, 숫자를 하나이상 무조건 포함
3. 숫자 앞부분0이 차이가 있는 부분

필요한 함수 및 메소드
1. isdigit
2. sort
3. 비교 함수

각 문자열에 대응되는 무언가를 만들면 좋을 듯.

두 번 최적화 함.
1. 구조체에서 Tail이 필요없어서 제거함.
2. 구조체에서 원본 string이 필요없어서 제거함.
*/

struct StrParts
{
    string head;
    int number;
    int idx;
};

bool comp(const StrParts &a, const StrParts &b)
{
    if (a.head < b.head)
    {
        return true;
    }
    else if (a.head == b.head)
    {
        if (a.number < b.number)
        {
            return true;
        }
        else if (a.number == b.number)
        {
            return a.idx < b.idx;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}

vector<string> solution(vector<string> files)
{
    vector<string> answer;
    vector<StrParts> parts;
    
    // 우선 순위를 비교하기 위해 구조체 안에 들어가는 모든 문자를 대문자로 통일
    int offset = 'a' - 'A';
    
    // files를 순회하면서 구조체를 채움
    for (int i = 0; i < files.size(); ++i)
    {
        string &temp = files[i];
        
        string h;
        
        int num = 0;
        
        int phase = 0; // 0 -> head, 1 -> number, 2 -> tail
        
        // temp를 순회하며 head와 number를 분리
        for (int j = 0; j < temp.length(); ++j)
        {
            if (!phase)
            {
                if (isdigit(temp[j]))
                {
                    num = temp[j] - '0';
                    ++phase;
                }
                else
                {
                    if (temp[j] > 'Z')
                    {
                        h.push_back(temp[j] - offset);
                    }
                    else
                    {
                        h.push_back(temp[j]);
                    }
                }
            }
            else if (phase == 1)
            {
                if (isdigit(temp[j]))
                {
                    num = num * 10 + temp[j] - '0';
                }
                else
                {
                    ++phase;
                }
            }
            else
            {
                break;
            }
        }
        
        parts.push_back({h, num, i});
    }
    
    sort(parts.begin(), parts.end(), comp);
    
    for (auto part : parts)
    {
        answer.push_back(files[part.idx]);
    }
    
    return answer;
}