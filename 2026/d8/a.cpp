#include <bits/stdc++.h>
#include "../helpers/parser.h"

using namespace std;
using ll = long long int;

//=======================================//

DEFINE_PARSE_INTERFACE(Input) {
	PARSE_SETUP;
	SKIP(char) = THROUGH(':');
	PARSE(string) seed = SINGLE();
	SKIP(char) = THROUGH(':');
	PARSE(uint64_t) start = SINGLE();
	SKIP(char) = THROUGH(':');
	PARSE(uint64_t) length = SINGLE();
};

Input input(std::cin);

auto first() {
	string str = input.seed();
	uint32_t pos = 0;
	while(str.size() <= input.start() + input.length()) {
		for (int32_t i=pos;i>=0;i--) {
			str.push_back(str[pos+i]);
		}
		++pos;
	}
	return string(str.begin() + input.start()-1, str.begin() + input.start()-1 + input.length());
}

auto second() {
	string str = input.seed();
	uint64_t pos = 0;
	uint64_t plus = 100000000000000ULL;
	while(str.size() <= input.start() + input.length() + 100000000) {
		for (int32_t i=pos;i>=0;i--) {
			str.push_back(str[pos+i]);
		}
		++pos;
	}
	uint64_t size = str.size();
	while(size + pos + 1 < input.start() + input.length() + plus) {
		size += pos + 1;
		++pos;
	}

	string res;
	for (int32_t i=pos;i>=0;i--) {
		res.push_back(str[pos+i]);
	}

	uint64_t start = input.start() + plus;
	start -= size;

	println("POS: {}, STR_SIZE: {}, SIZE: {}, RES_SIZE: {}", pos, str.size(), size, res.size());
	// println("RES: {}", res);

	return string(res.begin() + start - 1, res.begin() + start - 1 + input.length());
	
	// return 0;
}

int main() {
	println("First: {}", first());
	println("Second: {}", second());
	return 0;
}
