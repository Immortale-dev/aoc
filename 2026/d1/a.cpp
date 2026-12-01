#include <bits/stdc++.h>
#include "../helpers/parser.h"

using namespace std;
typedef long long int ll;

//=======================================//

DEFINE_PARSE_INTERFACE(Input) {
	PARSE_SETUP;
	PARSE(int) arr = UNTIL_END();
};

Input input(std::cin);

std::multimap<int, int, greater<int>> get_multimap() {
	std::unordered_map<int, int> m;
	for (auto a : input.arr) {
		m[a]++;
	}
	std::multimap<int, int, greater<int>> cnts;
	for (auto [val, cnt] : m) {
		cnts.insert({cnt, val});
	}
	return cnts;
}

ll first() {
	auto cnts = get_multimap();
	auto it = cnts.begin();
	ll res = it->second;
	++it;
	res *= it->second;
	++it;
	res *= it->second;
	return res;
}

ll second() {
	auto cnts = get_multimap();
	auto it = std::prev(cnts.end());
	ll res = it->second;
	--it;
	res *= it->second;
	--it;
	res *= it->second;
	return res;
}

int main() {
	cout << "First: " << first() << endl;
	cout << "Second: " << second() << endl;
	return 0;
}
