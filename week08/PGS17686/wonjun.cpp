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
    // head: 시작 ~ 숫자부 전
    string head = s.substr(0,numIdx);
    for (char& c : head) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    
    int numEnd = numIdx;
    while (numEnd < static_cast<int>(s.size()) && numEnd - numIdx < 5 && isdigit(static_cast<unsigned char>(s[numEnd]))) numEnd++;
    // number: 숫자부
    int number = (numIdx < numEnd) ? stoi(s.substr(numIdx, numEnd - numIdx)) : 0;
    return {s, head, number, order};
}

// 정렬기준: 1) head 대소문자X 정렬 2) num 정렬 3) 입력순서
bool cmpFile(const pstring& p1, const pstring& p2) {
    if (p1.head != p2.head) return p1.head < p2.head;
    if (p1.num != p2.num) return p1.num < p2.num;
    return p1.order < p2.order;
}

vector<string> solution(vector<string> files) {
    vector<pstring> parsed;
    parsed.reserve(files.size());

    // files를 pstring으로 변환
    for (int i = 0; i < static_cast<int>(files.size()); i++) {
        parsed.push_back(parseString(files[i], i));
    }
    // cmpFile 기준 정렬
    stable_sort(parsed.begin(), parsed.end(), cmpFile);

    vector<string> answer;
    answer.reserve(parsed.size());
    for (const auto& item : parsed) {
        answer.push_back(item.org);
    }
    return answer;
}