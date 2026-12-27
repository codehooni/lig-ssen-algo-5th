#include <string>
#include <vector>
#include <algorithm>

using namespace std;

/*
FILES 크기: 1000, 각 문자열 길이: 100
HEAD / NUMBER / (TAIL)   
문자 / 숫자    / 문자 + 숫자

1) HEAD 기준 정렬 (대소문자 비교X)
2) HEAD가 같으면 NUMBER 숫자값 기준 정렬
3) HEAD,NUMBER이 같으면 순서 유지

숫자 기준 SORT가 정상 작동하게 (1,2, ... 9,10, ... 0011, ... )
숫자: 0 ~ 99,999

NUMBER 구간을 찾아서 N자리 고정으로 만들면 정렬할수 있다.
*/
typedef struct {
    string org;
    string head;
    int num;
    int order;
} pstring;

// 문자열의 NUMBER 부분의 시작 인덱스 반환
vector<int> NIDX;
int returnNumberIdx(const string& s) {
    for (int i = 0; i < s.size(); i++) if (isdigit(static_cast<unsigned char>(s[i]))) return i;
    return static_cast<int>(s.size());
}
pstring parseString(const string& s, int order) {
   int numIdx = returnNumberIdx(s) ;
    
    string head = s.substr(0,numIdx);
    for (char& c : head) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    
    int numEnd = numIdx;
    while (numEnd < static_cast<int>(s.size()) && numEnd - numIdx < 5 && isdigit(static_cast<unsigned char>(s[numEnd]))) numEnd++;
    
    int number = (numIdx < numEnd) ? stoi(s.substr(numIdx, numEnd - numIdx)) : 0;
    return {s, head, number, order};
}

bool cmpFile(const pstring& a, const pstring& b) {
    if (a.head != b.head) return a.head < b.head;
    if (a.num != b.num) return a.num < b.num;
    return a.order < b.order;
}

vector<string> solution(vector<string> files) {
    vector<pstring> parsed;
    parsed.reserve(files.size());

    for (int i = 0; i < static_cast<int>(files.size()); i++) {
        parsed.push_back(parseString(files[i], i));
    }

    stable_sort(parsed.begin(), parsed.end(), cmpFile);

    vector<string> answer;
    answer.reserve(parsed.size());
    for (const auto& item : parsed) {
        answer.push_back(item.org);
    }
    return answer;
}