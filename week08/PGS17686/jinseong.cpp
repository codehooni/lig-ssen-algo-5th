#include <string>
#include <vector>
#include <cctype>
#include <algorithm>
#include <utility>

using namespace std;

/*
    시간 복잡도: O(NM) (N은 파일 수, M은 파일명 길이)
    접근 방식 및 선택 근거:
        1. 다수의 조건으로 정렬을 해야하므로 커스텀 정렬을 사용해야겠다고 생각함
        2. 정렬 조건을 그룹화하기 위한 구조체를 만들고 파일명을 조건별로 파싱한 후 정렬하면 되겠다고 생각함
    핵심 로직:
        1. 정렬 조건(head, number, order)을 저장하는 구조체를 만들고 각 파일명을 해당 조건으로 분리
        2. 문제에 주어진 조건 순서로 비교하는 함수를 만들어 커스텀 정렬 수행
        3. 정렬된 파일 정보에서 order를 통해 원본 파일명을 찾아 반환
*/

struct FileDesc {
    string head;
    int number;
    int order;
};

bool compareFile(const FileDesc &f1, const FileDesc &f2) {
    if (f1.head != f2.head) return f1.head < f2.head;
    if (f1.number != f2.number) return f1.number < f2.number;
    return f1.order < f2.order;
}

bool checkHead(const char ch) {
    return !isdigit((unsigned char)ch);
}

bool checkNumber(const char ch, const int curNum) {
    return isdigit((unsigned char)ch) && !(curNum / 10000);
}

vector<string> sortFiles(vector<string> &files) {
    vector<string> sorted;
    vector<FileDesc> desc;
    int order = 0;
    
    for (const string& f : files) {
        int i = 0;
        FileDesc fd = { "", 0, order++ };
        while (checkHead(f[i])) fd.head += tolower((unsigned char)f[i++]);
        while (checkNumber(f[i], fd.number)) fd.number = fd.number * 10 + f[i++] - '0';
        desc.push_back(move(fd));
    }

    sort(desc.begin(), desc.end(), compareFile);
    
    for (FileDesc fd : desc) {
        sorted.push_back(files[fd.order]);
    }
    
    return sorted;
}

vector<string> solution(vector<string> files) {
    return sortFiles(files);
}