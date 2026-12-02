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

std::array<uint32_t, 256> chars;

void prepare() {
	chars['r'] = 0;
	chars['o'] = 1;
	chars['y'] = 2;
	chars['g'] = 3;
	chars['b'] = 4;
	chars['v'] = 5;	
}

uint64_t next_pos(uint64_t pos, char c) {
	uint64_t ipos = chars[c];
	uint64_t rel_pos = pos%6;
	uint64_t add = ((ipos + 6) - rel_pos)%6;
	if (!add) add = 6;
	return pos + add;
}

auto first() {
	prepare();
	uint64_t pos = 0;
	for (char a : input.arr()) {
		pos = next_pos(pos, a);
	}
	return pos;
}

auto second() {
	prepare();
	std::unordered_map<char, uint64_t> cnts;
	for (char c : input.arr()) {
		cnts[c]++;
	}
	uint64_t pos = 0;
	uint64_t next_max = 0;
	char next_max_char = 0;
	do {
		next_max = pos;
		next_max_char = 0;
		for (auto& [key, val] : cnts) {
			if (!val) continue;
			uint64_t v = next_pos(pos, key);
			if (v > next_max) {
				next_max = v;
				next_max_char = key;
			}
		}
		if (next_max_char) {
			cnts[next_max_char]--;
			pos = next_pos(pos, next_max_char);
		}
	}while(next_max_char);
	return pos;
}

int main() {
	println("First: {}", first());
	println("Second: {}", second());
	return 0;
}
