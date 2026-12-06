#include <bits/stdc++.h>
#include "../helpers/parser.h"

using namespace std;
using ll = long long int;

//=======================================//

DEFINE_PARSE_INTERFACE(Input) {
	PARSE_SETUP;
	PARSE(std::string) buttons = UNTIL_END();
};

Input input(std::cin);

enum class Button {
	UNKNOWN = 0,
	PUSH = 1,
	MULT = 2,
	DIV = 3,
	SWAP = 4,
	OCT = 5,
	BKSP = 6,
};

int64_t m_push(int64_t val, int64_t num) {
	return val*10+num;
}
int64_t m_mult(int64_t val, int64_t num) {
	return val * num;
}
int64_t m_div(int64_t val, int64_t num) {
	return val / num;
}
int64_t m_swap(int64_t val, int64_t from, int64_t to) {
	if (val == 0 && from == 0) return to;
	int64_t ret = 0;
	int64_t mult = 1;
	while(val > 0) {
		int64_t v = (val%10);
		if (v == from) v = to;
		ret += mult * v;
		mult *= 10;
		val /= 10;
	}
	return ret;
}
int64_t m_oct(int64_t a) {
	int64_t mult = 1;
	int64_t ret = 0;
	while(a > 0) {
		ret = ret + (a%8)*mult;
		a = a / 8;
		mult*=10;
	}
	return ret;
}
int64_t m_bksp(int64_t val) {
	return val/10;
}

struct Command {
	Button button;
	int64_t a = 0;
	int64_t b = 0;	
};

Command parse_command(string_view s) {
	if (s.size() == 3) return {Button::PUSH, s[1]-'0'};
	if (s[1] == '*') return {Button::MULT, s[2]-'0'};
	if (s[1] == '/') return {Button::DIV, s[2]-'0'};
	if (s[1] == 'o') return {Button::OCT};
	if (s[1] == 'b') return {Button::BKSP};
	if (s[2] == '-') return {Button::SWAP, s[1]-'0', s[4]-'0'};
	unreachable();
}

int64_t run(int64_t v, Command& command) {
	switch(command.button) {
		case Button::PUSH : return m_push(v, command.a);
		case Button::MULT : return m_mult(v, command.a);
		case Button::DIV  : return m_div(v, command.a);
		case Button::SWAP : return m_swap(v, command.a, command.b);
		case Button::OCT  : return m_oct(v);
		case Button::BKSP : return m_bksp(v);
		default: unreachable();
	}
}

auto first() {
	std::vector<Command> commands;
	for (string_view s : input.buttons) {
		commands.push_back(parse_command(s));
	}
	std::unordered_set<int64_t> hash;
	hash.insert(0);

	for (int i=0;i<3;i++) {
		std::vector<int64_t> res;
		for (Command& c : commands) {
			for (int64_t v : hash) {
				int64_t r = run(v, c);
				if (hash.contains(r)) continue;
				res.push_back(r);
			}
		}
		for (int64_t v : res) hash.insert(v);
	}

	int64_t result = 0;
	for (int64_t v : hash) result += v;
	return result;
}

auto second() {
	std::vector<Command> commands;
	for (string_view s : input.buttons) {
		commands.push_back(parse_command(s));
	}
	vector<int> hash(10000, 0);
	hash[0] = 1;

	while (true) {
		std::vector<int64_t> res;
		for (Command& c : commands) {
			for (int i=0;i<hash.size();i++) {
				if (!hash[i]) continue;
				int64_t v = i;
				int64_t r = run(v, c);
				if (r >= 10000) continue;
				if (hash[r]) continue;
				res.push_back(r);
			}
		}
		for (int64_t v : res) hash[v] = 1;
		if (!res.size()) break;
	}

	int64_t result = 0;
	for (int i=0;i<hash.size();i++) {
		if (hash[i]) result += i;
	}
	return result;
}

int main() {
	println("First: {}", first());
	println("Second: {}", second());
	return 0;
}
