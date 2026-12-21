#include <bits/stdc++.h>
#include "../helpers/parser.h"

using namespace std;
using ll = long long int;

//=======================================//

DEFINE_PARSE_INTERFACE(Line) {
	PARSE_SETUP;
	PARSE(char) line = THROUGH_LINE();
};

DEFINE_PARSE_INTERFACE(Area) {
	PARSE_SETUP;
	PARSE(Line) arr = UNTIL('\n');
};

DEFINE_PARSE_INTERFACE(Input) {
	PARSE_SETUP;
	PARSE(Area) areas = UNTIL_END();
};

Input input(std::cin);

vector<vector<char>> get_area(Area& area) {
	vector<vector<char>> ret;
	for (Line& l : area.arr) {
		ret.push_back(vector<char>(l.line.begin(), l.line.end()));
	}
	return ret;
}

void find_paths(vector<vector<char>>& area, vector<vector<uint32_t>>& scores, uint32_t r, uint32_t c) {
	queue<pair<pair<uint32_t, uint32_t>, uint32_t>> q;
	q.push({{r,c}, 0});

	while(!q.empty()) {
		auto [pos, score] = q.front();
		auto [r,c] = pos;
		q.pop();

		if (area[r][c] == '#') continue;
		if (scores[r][c] <= score) continue;
		scores[r][c] = score;
		q.push({{r+1, c}, score+1});
		q.push({{r-1, c}, score+1});
		q.push({{r, c+1}, score+1});
		q.push({{r, c-1}, score+1});
	}
}

uint64_t shortest_path(vector<vector<char>>& area) {
	uint32_t H = area.size();
	uint32_t W = area[0].size();
	vector<vector<uint32_t>> scores(H, vector<uint32_t>(W, 1000000000));

	vector<pair<uint32_t, uint32_t>> starts;
	vector<pair<uint32_t, uint32_t>> ends;
	for (uint32_t r=0;r<H;++r) {
		for (uint32_t c=0;c<W;++c) {
			if (area[r][c] == '@') {
				starts.push_back({r,c});
			}
			if (area[r][c] == 'S') {
				ends.push_back({r,c});
			}
		}
	}

	for (auto [r,c] : starts) {
		find_paths(area, scores, r, c);
	}

	uint64_t res = 0;
	for (auto [r,c] : ends) {
		res += scores[r][c];
	}
	return res;
}


struct Pos {
	uint32_t r,c;
};

string make_hash(vector<Pos>& points) {
	string ret;
	for (Pos& p : points) {
		ret.append(to_string(p.r) + 'x' + to_string(p.c) + '|');
	}
	return ret;
}

void do_command(vector<vector<char>>& area, vector<Pos>& pts, int32_t pr, int32_t pc) {
	for (Pos& p : pts) {
		uint32_t ro = p.r;
		uint32_t co = p.c;
		p.r += pr;
		p.c += pc;
		if (area[p.r][p.c] == '#') {
			p = {ro, co};
		}
	}
}

struct Q {
	uint64_t score;
	string hash;
	uint32_t val;
	vector<Pos> points;

	bool operator < (const Q& other) const {
		return score > other.score;
	}
};

auto sqr(auto&& val)
{
	return val * val;
}

uint64_t calc_score(vector<Pos>& pts, vector<Pos>& ends, uint32_t val, vector<vector<uint32_t>>& scores) {
	uint64_t res = 0;
	for (uint32_t i=0;i<pts.size();++i) {
		auto [r,c] = pts[i];
		uint64_t sc = scores[r][c];
		res = max(res, sc);
	}
	return res + val;
}

uint64_t shortest_path_broad(vector<vector<char>>& area) {
	unordered_map<string, pair<uint32_t, vector<Pos>>> dp;
	uint32_t H = area.size();
	uint32_t W = area[0].size();
	vector<vector<uint32_t>> scores(H, vector<uint32_t>(W, 1000000000));

	vector<Pos> starts;
	vector<Pos> ends;
	for (uint32_t r=0;r<H;++r) {
		for (uint32_t c=0;c<W;++c) {
			if (area[r][c] == '@') {
				starts.push_back({r,c});
			}
			if (area[r][c] == 'S') {
				ends.push_back({r,c});
			}
		}
	}

	for (auto [r,c] : ends) {
		find_paths(area, scores, r, c);
	}

	priority_queue<Q> q;
	q.push({
		1,
		make_hash(starts),
		0u,
		starts,
	});

	while(!q.empty()) {
		auto [score, hsh, val, pts] = q.top();
		q.pop();

		auto it = dp.find(hsh);
		if (it != dp.end() && it->second.first <= val) {
			continue;
		}

		{
			vector<Pos> go = pts;
			do_command(area, go, -1, 0);
			q.push({calc_score(go, ends, val+1, scores), make_hash(go), val+1, std::move(go)});
		}
		{
			vector<Pos> go = pts;
			do_command(area, go, 1, 0);
			q.push({calc_score(go, ends, val+1, scores), make_hash(go), val+1, std::move(go)});
		}
		{
			vector<Pos> go = pts;
			do_command(area, go, 0, -1);
			q.push({calc_score(go, ends, val+1, scores), make_hash(go), val+1, std::move(go)});
		}
		{
			vector<Pos> go = pts;
			do_command(area, go, 0, 1);
			q.push({calc_score(go, ends, val+1, scores), make_hash(go), val+1, std::move(go)});
		}

		dp.insert({hsh, {val, pts}});

		bool good = true;
		for (uint32_t i=0;i<pts.size();i++) {
			good &= (pts[i].r == ends[i].r);
			good &= (pts[i].c == ends[i].c);
		}
		if (good) break;
	}
	
	string end_hash = make_hash(ends);
	uint32_t ret = dp[end_hash].first;

	return ret;
}

auto first() {
	vector<uint64_t> res;
	for (Area& a : input.areas) {
		vector<vector<char>> area = get_area(a);
		res.push_back(shortest_path(area));
	}
	uint64_t result = 1;
	for (uint64_t a : res) result *= a;
	return result;
}

auto second() {
	vector<uint64_t> res;
	for (Area& a : input.areas) {
		vector<vector<char>> area = get_area(a);
		res.push_back(shortest_path_broad(area));
	}
	uint64_t result = 1;
	for (uint64_t a : res) result *= a;
	return result;
}

int main() {
	println("First: {}", first());
	println("Second: {}", second());
	return 0;
}
