#include <bits/stdc++.h>
#include "../helpers/parser.h"

using namespace std;
using ll = long long int;

//=======================================//

DEFINE_PARSE_INTERFACE(Input) {
	PARSE_SETUP;
	PARSE(std::string) lines = UNTIL_END();
};

Input input(std::cin);

auto first() {
	const uint32_t H = input.lines.size();
	const uint32_t W = input.lines[0].size();
	uint32_t ret = 0;
	for (uint32_t r=0;r<H;++r) {
		for (uint32_t c=0;c<W;++c) {
			for (uint32_t k=1;k<std::max(H,W);k++) {
				if (r + k >= H || c + k >= W) break;
				if (
					input.lines[r][c] == '#'
					&& input.lines[r+k][c] == '#'
					&& input.lines[r][c+k] == '#'
					&& input.lines[r+k][c+k] == '#'
				) {
					ret++;
				}
			}
		}
	}
	return ret;
}

struct Pt {
	int32_t r;
	int32_t c;
};

bool point_valid(Pt& p, uint32_t H, uint32_t W) {
	return (p.r >= 0 && p.c >= 0 && p.r < H && p.c < W);
}

auto second() {
	const uint32_t H = input.lines.size();
	const uint32_t W = input.lines[0].size();
	uint32_t ret = 0;
	for (int32_t r=0;r<H;++r) {
		for (int32_t c=0;c<W;++c) {
			for (int32_t rr=1;rr<std::max(H,W);rr++) {
				for (int32_t cc=1;cc<std::max(H,W);cc++) {
					Pt p1 = {r+rr, c+cc};
					Pt p2 = {r-cc, c+rr};
					Pt p3 = {p2.r+rr, p2.c+cc};
					vector<Pt> pts{Pt{r,c}, p1, p2, p3};
					bool skip = false;
					for (auto& p : pts) if (!point_valid(p, H, W)) {
						skip = true;
						break;
					}
					if (skip) break;
					uint32_t scnt = 0;
					for (auto& p : pts) scnt += input.lines[p.r][p.c] == '#';
					ret += scnt == 4;
				}
			}
		}
	}
	return ret + first();
}

int main() {
	println("First: {}", first());
	println("Second: {}", second());
	return 0;
}
