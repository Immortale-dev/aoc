#include <bits/stdc++.h>
#include "../helpers/parser.h"

using namespace std;
using ll = long long int;

//=======================================//

DEFINE_PARSE_INTERFACE(Input) {
	PARSE_SETUP;
	PARSE(std::string) arr = UNTIL_END();
};

Input input(std::cin);

size_t cnt(std::string_view str) {
	for (size_t i=1;i<str.size();i++) {
		size_t start=i;
		bool good = true;
		std::string comp(str.begin(), str.begin() + i);
		while(good && start < str.size()) {
			for (size_t j=0;j<i;j++) {
				if (j + start >= str.size()) break;
				char& c = comp[j];
				char o = str[j+start];
				if (o == '?') continue;
				if (c == '?') {
					c = o;
					continue;
				}
				if (o == c) continue;
				good = false;
			}
			start += i;
		}
		if (good) return i;
	}
	return str.size();
}

auto first() {
	size_t res = 0;
	for (std::string_view s : input.arr) {
		size_t val = cnt(s);
		res += val;
	}
	return res;
}

auto second() {
	std::string str;
	for (std::string_view s : input.arr) {
		str.insert(str.end(), s.begin(), s.end());
	}
	return cnt(str);
}

int main() {
	println("First: {}", first());
	println("Second: {}", second());
	return 0;
}
