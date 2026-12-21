#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// 접근 방법 : 
// 전체 가게로부터 M개의 가게를 고른 모든 조합을 탐색하여 최소치를 검사.
// 자료구조 : 
// 좌표 구조체 Coordinate를 저장하기 위해 vector 사용. 조합 생성을 위해 string 사용.
// 시간 복잡도 : 
// O(N^2 + C(K,M)*(K+H*M) ).	K : 전체 가게의 개수, H : 전체 집의 개수.

struct Coordinate {
	int row;
	int col;
};

// N, M의 값을 저장. 입력에서 주어진 집의 좌표와 가게의 좌표를 벡터에 저장.
// 입력에서 확인된 가게의 개수와 M의 값을 가지고 탐색용 이진수 문자열의 초기치를 입력.
void input(int& N,int& M,vector<Coordinate>& house_list,vector<Coordinate>& KFC_list,string& search_number) {
	cin >> N >> M;
	for (int i = 1;i <= N;i++) {
		for (int j = 1;j <= N;j++) {
			int temp;
			cin >> temp;

			if (temp==1) {
				house_list.push_back({i,j});
			}
			else if (temp==2) {
				KFC_list.push_back({i,j});
			}
		}
	}
	while (search_number.size()<M) {
		search_number += '0';
	}
	while (search_number.size() < KFC_list.size()) {
		search_number += '1';
	}
	return;
}

// 두 지점 거리 반환.
int street_distance(Coordinate point1,Coordinate point2) {
	return abs(point1.row- point2.row) + abs(point1.col- point2.col);
}
// 집 하나로부터 가장 가까운 가게까지의 거리를 반환.
int kfc_distance(Coordinate house,vector<Coordinate>& every_shop) {
	int answer = 50 * 2;	// 치킨거리의 최대치보다 큰 값을 초기치로 사용.
	for (Coordinate shop: every_shop) {
		answer = min(answer,street_distance(house,shop));
	}
	return answer;
}
// 집의 좌표 벡터와 가게 좌표 벡터가 주어질 때 도시 치킨 거리를 반환.
int city_kfc_distance(vector<Coordinate>& every_house, vector<Coordinate>& every_shop) {
	int answer = 0;
	for (Coordinate house:every_house) {
		answer += kfc_distance(house, every_shop);
	}
	return answer;
}
// 전체 가게 좌표 벡터와 탐색용 이진수 문자열이 주어질 때, 대응하는 가게 좌표 벡터를 반환.
vector<Coordinate> selected_kfc_list(vector<Coordinate>& every_kfc_list,string masking_number) {
	vector<Coordinate> answer = {};
	int length = masking_number.size();
	for (int i = 0;i < length;i++) {
		if (masking_number[i]=='0') {
			answer.push_back(every_kfc_list[i]);
		}
	}
	return answer;
}

int minimum_city_distance(vector<Coordinate>& kfc_list, vector<Coordinate>& house_list, string& search_number) {
	int answer = 50 * 2 * 100;	// 치킨 거리의 최대치와 집의 개수의 최대치를 곱한 초기값.
	do {
		vector<Coordinate> selected_shop = selected_kfc_list(kfc_list, search_number);
		int new_city_distance = city_kfc_distance(house_list, selected_shop);
		answer = min(answer, new_city_distance);
	} while (next_permutation(search_number.begin(), search_number.end()));
	return answer;
}

int main() {
	cin.tie(nullptr);

	int N, M;
	vector<Coordinate> house_list = {};
	vector<Coordinate> kfc_list = {};
	string search_number = "";

	input(N,M,house_list,kfc_list,search_number);
	cout << minimum_city_distance(kfc_list,house_list,search_number);

	return 0;
}