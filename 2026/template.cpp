#include <bits/stdc++.h>
#include "../helpers/parser.h"

using namespace std;
using ll = long long int;

//=======================================//

DEFINE_PARSE_INTERFACE(Input) {
	PARSE_SETUP;
	
};

Input input(std::cin);

auto first() {
	return 0;
}

auto second() {
	return 0;
}

int main() {
	println("First: {}", first());
	println("Second: {}", second());
	return 0;
}
