#include <string>
#include <vector>

using namespace std;
string u;


#include <string>
#include <utility>
using namespace std;


bool check(string s) {
    int cnt = 0;

    for (char c : s) {
        if (c == '(') cnt++;
        else cnt--;
        if (cnt < 0) return false;
    }

    return cnt == 0;
}

pair<string, string> firstStep(string w) {
    if (w.empty()) return {"", ""};

    int cnt = 0;
    string u = "";
    string v = "";

    for (int i = 0; i < w.length(); i++) {
        if (w[i] == '(') cnt++;
        else cnt--;

        if (cnt == 0) {
            u = w.substr(0, i + 1);
            v = w.substr(i + 1);
            break;
        }
    }

    return {u, v};
}



string twoStep(string w){
    string result = "";

    for (int i = 1; i < w.length() - 1; i++) {
        result += w[i] == ')' ? '(' : ')';
    }

    return result;
}

string solution(string p) {
    if (p.empty()) return "";

    auto [u, v] = firstStep(p);

    if (check(u)) {
        return u+solution(v);
    } else { 
        return "(" + solution(v)+ ")" + twoStep(u);
    }

    return "";
}

