#include <string>
#include <vector>
#include <algorithm>

using namespace std;

/*
1. 핵심 로직: 문자열에서 NUMBER 부분의 인덱스를 찾은 뒤 pstring 구조체 (HEAD + NUMBER, 입력순서)를 생성하여 정렬
2. 선택 근거: 출력을 위한 원본이 필요하고, 정렬도 같이 해야하므로 구조체를 생성하여 정렬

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
    // 최대 5자리까지 NUMBER 부분을 확인
    while (numEnd < static_cast<int>(s.size()) && numEnd - numIdx < 5 && isdigit(static_cast<unsigned char>(s[numEnd]))) numEnd++;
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
