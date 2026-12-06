#include <iostream>
#include <string>
#include <vector>
#include <queue>

using namespace std;

char command[] = { 'D', 'S','L','R' };
int number[10002];



vector<pair<int, int>> input_data() {
	int n, a, b;
	cin >> n;
	vector<pair<int, int>> v;
	for (int i = 0; i < n; i++) {
		cin >> a >> b;
		v.push_back({ a,b });
	}

	return v;
}

pair<string, int> func(char command, int num, string prev) {
	int result;
	pair<string, int> p;
	if (command == 'D') {
		result = num * 2;
		if (result > 9999) result %= 10000;
	}
	else if (command == 'S') {
		if (num == 0) result = 9999;
		else result = num - 1;

	}
	else if (command == 'L') {
		//if (!prev.empty() && prev.back() == 'R') result = -1;
		result = ((num % 1000) * 10) + (num / 1000);

	}
	else {
		//if (!prev.empty() && prev.back() == 'L') result = -1;
		result = ((num % 10) * 1000) + (num / 10);
	}

	p = { prev + command, result };
	return p;
}


void BFS(int a, int b) {

	pair<string, int> p = { "", a };
	queue<pair<string, int>> q;
	q.push(p);

	while (!q.empty()) {
		pair<string, int> cur = q.front();
		q.pop();
		string com = cur.first;
		int num = cur.second;
		number[num]++;


		for (int i = 0; i < 4; i++) { 
			pair<string, int> res = func(command[i], num, com);
			//if (res.second == -1) continue;
			if (number[res.second] > 0) continue;
			if (res.second == b) {
				cout << res.first << '\n';
				return;
			}
			q.push(res);
			number[res.second]++;
		}

	}
}

int main() {
	vector<pair<int, int>> v;
	v = input_data();
	for (int i = 0; i < v.size(); i++) {
		fill(number, number + 10002, 0);
		BFS(v[i].first, v[i].second);
	}
}