#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
using namespace std;
/*
핵심로직 : 문자열을 HEAD, NUMBER로 나누어 정렬,
            head는 소문자로 바꾸어 비교, number은 정수로 변환하여 비교, 같으면 입력 순서대로 정렬
            이후 sort로 정렬

사용근거 : 문자는대소문자 구분안해야되고, 숫자는 0으로 시작할 수 있으므로 정수로 변환하여 비교해야한다는 점에서 구현했습니다.
시가복잡도 : O(NlogN)


*/
struct File {
    string head;   // 소문자로 바꾼 HEAD
    int number;    // NUMBER 값
    int index;     // 원래 입력 순서
};

File parse(const string& s, int index) {
    int i = 0;
    string head;
    while (i < s.size() && !isdigit(s[i])) head += tolower(s[i++]);

    int number = 0;
    for (int len = 0; len < 5 && i < s.size() && isdigit(s[i]); ++len)
        number = number * 10 + (s[i++] - '0');

    return {head, number, index};
}

vector<string> solution(vector<string> files) {
    vector<File> v;
    for (int i = 0; i < files.size(); ++i) v.push_back(parse(files[i], i));

    sort(v.begin(), v.end(), [](const File& a, const File& b) {
        if (a.head != b.head) return a.head < b.head;
        if (a.number != b.number) return a.number < b.number;
        return a.index < b.index;   // 둘 다 같으면 입력 순서
    });

    vector<string> answer;
    for (const File& f : v) answer.push_back(files[f.index]);
    return answer;
}