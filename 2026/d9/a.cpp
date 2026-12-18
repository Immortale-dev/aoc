#include <bits/stdc++.h>
#include <cassert>
#include "../helpers/parser.h"

using namespace std;
using ll = long long int;

//=======================================//

DEFINE_PARSE_INTERFACE(Input) {
	PARSE_SETUP;
	PARSE(string) grid = UNTIL_END();	
};

Input input(std::cin);

struct Pos {
	uint32_t r,c;
};

struct Pattern {
	char pattern;
	unordered_set<char> top;
	unordered_set<char> right;
	unordered_set<char> left;
	unordered_set<char> bot;	
};

vector<Pattern> patterns {
	Pattern {
		.pattern='-',
		.top=unordered_set{'L', 'J', '.', '#', '-'},
		.right=unordered_set{'-', 'J', '7', '.'},
		.left=unordered_set{'-', 'L', 'F', '.'},
		.bot=unordered_set{'7', 'F', '-', '#', '.'},	
	},
	Pattern {
		.pattern='|',
		.top=unordered_set{'7', 'F', '|', '.'},
		.right=unordered_set{'F', 'L', '|', '#', '.'},
		.left=unordered_set{'J', '7', '|', '#', '.'},
		.bot=unordered_set{'L', 'J', '|', '.'},
	},
	Pattern {
		.pattern='L',
		.top=unordered_set{'F', '7', '|', '.'},
		.right=unordered_set{'J', '7', '-', '.'},
		.left=unordered_set{'J', '7', '|', '#', '.'},
		.bot=unordered_set{'7', 'F', '-', '#', '.'},
	},
	Pattern {
		.pattern='J',
		.top=unordered_set{'F', '7', '|', '.'},
		.right=unordered_set{'L', 'F', '|', '.', '#'},
		.left=unordered_set{'L', 'F', '-', '.'},
		.bot=unordered_set{'7', 'F', '-', '#', '.'},
	},
	Pattern {
		.pattern='F',
		.top=unordered_set{'L', 'J', '-', '.', '#'},
		.right=unordered_set{'J', '7', '-', '.'},
		.left=unordered_set{'J', '7', '|', '#', '.'},
		.bot=unordered_set{'J', 'L', '|', '.'},
	},
	Pattern {
		.pattern='7',
		.top=unordered_set{'L', 'J', '-', '.', '#'},
		.right=unordered_set{'L', 'F', '|', '#', '.'},
		.left=unordered_set{'L', 'F', '-', '.'},
		.bot=unordered_set{'J', 'L', '|', '.'},
	},
};

char deduce(vector<vector<char>>& grid, uint32_t r, uint32_t c) {
	vector<char> pats;
	for (const Pattern& pat : patterns) {
		if (
			pat.top.contains(grid[r-1][c])
			&& pat.right.contains(grid[r][c+1])
			&& pat.left.contains(grid[r][c-1])
			&& pat.bot.contains(grid[r+1][c])
		) {
			pats.push_back(pat.pattern);
		}
	}

	if (pats.size() == 1) {
		return pats.front();
	}
	return 0;
}

unordered_map<char, uint64_t> times{
	{'|', 2},
	{'-', 3},
	{'F', 5},
	{'7', 7},
	{'L', 11},
	{'J', 13},
};

auto first() {
	uint32_t H = input.grid.size();
	uint32_t W = input.grid[0].size();
	vector<vector<char>> grid(H+2, vector<char>(W+2, '#'));

	for (uint32_t r=0;r<H;r++) {
		for (uint32_t c=0;c<W;c++) {
			grid[r+1][c+1] = input.grid[r][c];
		}
	}

	queue<Pos> q;
	for (uint32_t r=1;r<=H;r++) {
		for (uint32_t c=1;c<=W;c++) {
			q.push({r,c});
		}
	}

	while(!q.empty()) {
		auto [r,c] = q.front();
		q.pop();

		if (grid[r][c] != '.') continue;

		char ch = deduce(grid, r, c);
		if (ch == 0) continue;

		grid[r][c] = ch;

		q.push({r+1, c});
		q.push({r-1, c});
		q.push({r, c+1});
		q.push({r, c-1});
	}

	#ifdef PRINT
	for (uint32_t r=1;r<=H;r++) {
		for (uint32_t c=1;c<=W;c++) {
			cout << grid[r][c];
		}
		cout << endl;
	}
	#endif

	uint64_t res = 0;
	for (uint32_t r=1;r<=H;r++) {
		for (uint32_t c=1;c<=W;c++) {
			if (grid[r][c] != '.' && grid[r][c] != '#') {
				res += (1 + r-1 + (c-1)*1000) * times[grid[r][c]];
			}
		}
	}

	return res;
}

struct Change {
	uint32_t b, data_b, a, sizes_a;	
};

struct DSU {
	DSU(uint32_t size) : data(size), sizes(size) {
		for (uint32_t i=0;i<size;i++) {
			data[i] = i;
			sizes[i] = 1;
		}
	}

	uint32_t find(uint32_t index) {
		while(data[index] != index) index = data[index];
		return index;
	}

	bool add(uint32_t a, uint32_t b) {
		uint32_t ra = find(a);
		uint32_t rb = find(b);
		if (ra == rb) {
			return false;
		}
		if (sizes[ra] < sizes[rb]) swap(ra, rb);

		changes.push_back({rb, data[rb], ra, sizes[ra]});
		data[rb] = ra;
		sizes[ra] += sizes[rb];
		return true;
	}

	uint32_t snapshot() const {
		return changes.size();
	}

	void rollback(uint32_t snp) {
		while(changes.size() > snp) {
			auto [b, data_b, a, sizes_a] = changes.back();
			changes.pop_back();
			data[b] = data_b;
			sizes[a] = sizes_a;
		}
	}

	vector<uint32_t> data;
	vector<uint32_t> sizes;
	vector<Change> changes;
};

uint32_t H=0,W=0;

uint32_t get_id(uint32_t r, uint32_t c) {
	return r*(W+5) + c;
}

vector<char> get_variants(vector<vector<char>>& grid, uint32_t r, uint32_t c) {
	vector<char> pats;
	for (const Pattern& pat : patterns) {
		if (
			pat.top.contains(grid[r-1][c])
			&& pat.right.contains(grid[r][c+1])
			&& pat.left.contains(grid[r][c-1])
			&& pat.bot.contains(grid[r+1][c])
		) {
			pats.push_back(pat.pattern);
		}
	}
	return pats;
}

bool try_index(uint32_t index, vector<Pos>& positions, vector<vector<char>>& grid, DSU& dsu) {
	if (index >= positions.size()) return true;
	Pos p = positions[index];
	vector<char> variants = get_variants(grid, p.r, p.c);
	for (char ch : variants) {
		uint32_t snapshot = dsu.snapshot();
		grid[p.r][p.c] = ch;

		Pos p1,p2;
		if (ch == '-') {
			p1 = {p.r, p.c-1};
			p2 = {p.r, p.c+1};
		} else if (ch == '|') {
			p1 = {p.r-1, p.c};
			p2 = {p.r+1, p.c};
		} else if (ch == 'L') {
			p1 = {p.r-1, p.c};
			p2 = {p.r, p.c+1};
		} else if (ch == 'F') {
			p1 = {p.r+1, p.c};
			p2 = {p.r, p.c+1};
		} else if (ch == 'J') {
			p1 = {p.r-1, p.c};
			p2 = {p.r, p.c-1};
		} else if (ch == '7') {
			p1 = {p.r+1, p.c};
			p2 = {p.r, p.c-1};
		} else {
			assert(false);
		}

		char p1c = grid[p1.r][p1.c];
		char p2c = grid[p2.r][p2.c];
		if (p1c != '.' && p1c != '#' && p2c != '.' && p2c != '#') {
			uint32_t pid1 = dsu.find(get_id(p1.r, p1.c));
			uint32_t pid2 = dsu.find(get_id(p2.r, p2.c));

			if (pid1 == pid2) {
				if (index == positions.size()-1) return true;
				grid[p.r][p.c] = '.';
				continue;
			}

			dsu.add(pid1, pid2);
			dsu.add(pid1, get_id(p.r, p.c));
		} else if(p1c != '.' && p1c != '#') {
			dsu.add(get_id(p1.r, p1.c), get_id(p.r, p.c));
		} else if(p2c != '.' && p2c != '#') {
			dsu.add(get_id(p2.r, p2.c), get_id(p.r, p.c));
		}

		if (try_index(index+1, positions, grid, dsu)) return true;

		dsu.rollback(snapshot);
		grid[p.r][p.c] = '.';
	}

	return false;
}

auto second() {
	H = input.grid.size();
	W = input.grid[0].size();
	vector<vector<char>> grid(H+2, vector<char>(W+2, '#'));

	for (uint32_t r=0;r<H;r++) {
		for (uint32_t c=0;c<W;c++) {
			grid[r+1][c+1] = input.grid[r][c];
		}
	}

	queue<Pos> q;
	for (uint32_t r=1;r<=H;r++) {
		for (uint32_t c=1;c<=W;c++) {
			q.push({r,c});
		}
	}

	while(!q.empty()) {
		auto [r,c] = q.front();
		q.pop();

		if (grid[r][c] != '.') continue;

		char ch = deduce(grid, r, c);
		if (ch == 0) continue;

		grid[r][c] = ch;

		q.push({r+1, c});
		q.push({r-1, c});
		q.push({r, c+1});
		q.push({r, c-1});
	}

	//////

	vector<Pos> empty;
	for (uint32_t r=1;r<=H;r++) {
		for (uint32_t c=1;c<=W;c++) {
			if (grid[r][c] == '.') empty.push_back({r,c});
		}
	}

	DSU dsu((H+5)*(W+5)+10);
	for (uint32_t r=1;r<=H;++r) {
		for (uint32_t c=1;c<=W;++c) {
			if (grid[r][c] != '.' && grid[r][c] != '#') {
				Pos p1, p2;
				char ch = grid[r][c];
				if (ch == '-') {
					p1 = {r, c-1};
					p2 = {r, c+1};
				} else if (ch == '|') {
					p1 = {r-1, c};
					p2 = {r+1, c};
				} else if (ch == 'L') {
					p1 = {r-1, c};
					p2 = {r, c+1};
				} else if (ch == 'F') {
					p1 = {r+1, c};
					p2 = {r, c+1};
				} else if (ch == 'J') {
					p1 = {r-1, c};
					p2 = {r, c-1};
				} else if (ch == '7') {
					p1 = {r+1, c};
					p2 = {r, c-1};
				} else {
					assert(false);
				}

				char p1c = grid[p1.r][p1.c];
				char p2c = grid[p2.r][p2.c];
				if (p1c != '.' && p1c != '#') {
					dsu.add(get_id(p1.r, p1.c), get_id(r,c));
				}
				if (p2c != '.' && p2c != '#') {
					dsu.add(get_id(p2.r, p2.c), get_id(r,c));
				}
			}
		}
	}

	if(!try_index(0, empty, grid, dsu)) {
		return 0ul;
	}

	uint64_t res = 0;
	for (uint32_t r=1;r<=H;r++) {
		for (uint32_t c=1;c<=W;c++) {
			if (grid[r][c] != '.' && grid[r][c] != '#') {
				res += (1 + r-1 + (c-1)*1000) * times[grid[r][c]];
			}
		}
	}

	#ifdef PRINT
	for (uint32_t r=1;r<=H;r++) {
		for (uint32_t c=1;c<=W;c++) {
			cout << grid[r][c];
		}
		cout << endl;
	}
	#endif

	return res;
}

int main() {
	println("First: {}", first());
	println("Second: {}", second());
	return 0;
}
