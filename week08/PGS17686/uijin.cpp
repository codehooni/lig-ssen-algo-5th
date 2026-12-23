#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// 접근 과정 : 
// 1. 각 파일명을 HEAD, NUMBER, 원본 문자열로 분리하여 구조체에 저장.(TAIL은 정렬에 영향이 없으므로 생략.)
//      HEAD의 알파벳은 대문자로 통일하고, NUMBER는 앞에 '0'을 추가하여 5자리 문자열로 통일.
// 2.파일명에 대응하는 구조체를 벡터에 저장.
// 3.HEAD 오름차순, NUMBER 오름차순을 기준으로 정렬.
//  두 값이 동일할 경우 기존 입력 순서를 유지하기 위해 stable_sort() 사용.
// 4.정렬된 구조체 벡터에서 원본 파일명을 추출하여 반환.
// 
// 자료구조 :
// - struct : HEAD, NUMBER, 원본 파일명을 함께 관리하기 위해 사용.
// - string : 파일명의 분리 및 동일한 길이의 NUMBER 비교를 위해 사용.
// - vector : 파일명별 구조체를 저장하고 정렬하기 위해 사용.
// 
// 시간 복잡도 : 
// O(NL * log(N)). N : 파일명의 개수. L : 파일명의 최대 길이.

struct divided_names {   // 순서 정렬용 구조체.
    string HEAD;
    string NUMBER;
    string ORIGINAL;
};
divided_names new_file_names(const string& s) { // 파일명 하나가 주어질 때 {HEAD,NUMBER,원본 명칭}을 구조체로 반환.
    string H1 = "";
    string N1 = "";
    string O1 = s;

    int mission = 1;

    for (char c : s) { // 입력 문자열을 한 글자씩 탐색하며 구조체 문자열 갱신.
        if (mission == 1) {
            if (isdigit(c)) {
                N1 += c;
                mission++;
            }
            else {
                H1 += (isalpha(c) ? toupper(c) : c); // HEAD 순서 비교를 위해 알파벳은 대문자로 통일.
            }
        }

        else if (mission == 2 && N1.size() < 5) {
            if (isdigit(c)) {
                N1 += c;
            }
            else {
                mission++;
            }
        }
        else if (mission == 3) {
            break;
        }
    }
    while (N1.size() < 5) { // NUMBER의 길이가 5보다 작을 경우 "0"추가해서 비교 기준 통일.
        N1 = "0" + N1;
    }

    return { H1,N1,O1 };
}

bool sort_bool(const divided_names& d1, const divided_names& d2) {  // 구조체 벡터 정렬용 bool.
    if (d1.HEAD != d2.HEAD) {
        return d1.HEAD < d2.HEAD;
    }
    else {
        return d1.NUMBER < d2.NUMBER;
    }
}

vector<string> solution(vector<string> files) {
    vector<divided_names> dn = {};
    for (string s : files) {
        dn.push_back(new_file_names(s));    // 입력 벡터에서 주어진 파일명을 구조체로 변환해 벡터에 삽입.
    }
    // HEAD & NUMBER가 동일할 경우, 원래 입력에 주어진 순서를 유지하기 위해 stable_sort()사용.
    stable_sort(dn.begin(), dn.end(), sort_bool);

    vector<string> answer = {};   // 정렬된 구조체에서 파일명만 추출한 벡터.
    for (divided_names d : dn) {
        answer.push_back(d.ORIGINAL);
    }

    return answer;
}