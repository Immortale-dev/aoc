#include <bits/stdc++.h>
#include <cassert>

#include "../helpers/parser.h"

using namespace std;
using ll = long long int;

//=======================================//

DEFINE_PARSE_INTERFACE(ConnArr) {
	PARSE_SETUP;
	SKIP(char) = SINGLE();
	PARSE(uint32_t) val = SINGLE();	
};

DEFINE_PARSE_INTERFACE(Conn) {
	PARSE_SETUP;
	PARSE(uint32_t) from = SINGLE();
	PARSE(ConnArr) to = THROUGH_LINE();	
};

DEFINE_PARSE_INTERFACE(Input) {
	PARSE_SETUP;
	PARSE(Conn) wires = UNTIL_END();
};

Input input(std::cin);

struct Pos {
	uint32_t r, c;
};

unordered_map<uint32_t, uint32_t> make_visit_map(uint32_t v, unordered_map<uint32_t, unordered_set<uint32_t>>& graph) {
	queue<std::pair<uint32_t, uint32_t>> q;
	q.push({v,0});
	unordered_map<uint32_t, uint32_t> visited;

	while(!q.empty()) {
		auto [id, cnt] = q.front();
		q.pop();
		if (visited.contains(id) && visited[id] <= cnt) continue;
		visited[id] = cnt;
		for (uint32_t d : graph[id]) {
			q.push({d, cnt+1});
		}
	}

	return visited;
}

auto first() {
	vector<vector<uint32_t>> grid(50, vector<uint32_t>(50, 0));
	unordered_map<uint32_t, unordered_set<uint32_t>> graph;

	unordered_set<uint32_t> all;
	for (auto& c : input.wires) {
		all.insert(c.from());
		for (auto& a : c.to) {
			graph[c.from()].insert(a.val());
			graph[a.val()].insert(c.from());
			all.insert(a.val());
		}
	}

	uint32_t all_cnt = all.size();
	uint32_t size = sqrt(all_cnt);

	vector<uint32_t> corners;
	for (auto& [from, to] : graph) {
		if (to.size() == 2) corners.push_back(from);
	}

	unordered_map<uint32_t, uint32_t> cnts;
	for (uint32_t v : corners) {
		auto visited = make_visit_map(v, graph);

		for (auto [key, val] : visited) {
			if (val == size-1) {
				cnts[key]++;
			}
		}
	}

	for (auto [key, val] : cnts) {
		if (val == 4) {
			return key;
		}
	}
	
	return 0u;
}

uint32_t hash_pos(uint32_t r, uint32_t c) {
	return r * 1000 + c;
}

auto second() {
	vector<vector<uint32_t>> grid(50, vector<uint32_t>(50, 0));
	unordered_map<uint32_t, unordered_set<uint32_t>> graph;

	for (auto& c : input.wires) {
		for (auto& a : c.to) {
			graph[c.from()].insert(a.val());
			graph[a.val()].insert(c.from());
		}
	}

	vector<pair<uint32_t, Pos>> pts{
		{1, Pos{47, 30}},
		{2, Pos{29, 59}},
		{3, Pos{56, 35}}
	};

	unordered_map<uint32_t, uint32_t> ints;
	for (auto [key, pos] : pts) {
		auto visited = make_visit_map(key, graph);
		uint32_t dist = visited[2026];

		for (uint32_t i=0;i<=dist;i++) {
			uint32_t pr = i;
			uint32_t pc = dist-i;

			ints[hash_pos(pos.r + pr, pos.c + pc)]++;
			if (pc > 0) {
				ints[hash_pos(pos.r + pr, pos.c - pc)]++;
			}
			if (pr > 0) {
				ints[hash_pos(pos.r - pr, pos.c + pc)]++;
			}
			if (pr > 0 && pc > 0) {
				ints[hash_pos(pos.r - pr, pos.c - pc)]++;
			}
		}
	}

	std::string ret = "one of:\n";
	for (auto [key, val] : ints) {
		if (val > 2) {
			uint32_t c = key%1000;
			uint32_t r = key/1000;
			ret += format("  {},{}\n", r, c);
		}
	}
	return ret;
}

int main() {
	println("First: {}", first());
	println("Second: {}", second());
	return 0;
}
