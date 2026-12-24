#include <bits/stdc++.h>
#include <cassert>
#include "../helpers/parser.h"

using namespace std;
using ll = long long int;

//=======================================//

DEFINE_PARSE_INTERFACE(Line) {
	PARSE_SETUP;
	PARSE(char) data = THROUGH_LINE();
};

DEFINE_PARSE_INTERFACE(Grid) {
	PARSE_SETUP;
	PARSE(Line) lines = UNTIL('\n');
	SKIP(char) = SINGLE('\n');
};

DEFINE_PARSE_INTERFACE(Room) {
	PARSE_SETUP;
	SKIP(string) = SINGLE("Room");
	SKIP(char) = SINGLE(' ');
	SKIP(char) = SINGLE('"');
	PARSE(char) id = SINGLE();
	SKIP(char) = THROUGH_LINE();
	SKIP(char) = SINGLE('\n');
	PARSE(Grid) recursive = SINGLE();
	PARSE(Grid) mundane = SINGLE();
};

DEFINE_PARSE_INTERFACE(Input) {
	PARSE_SETUP;
	PARSE(Room) rooms = UNTIL_END();
};

Input input(std::cin);

struct R{
	vector<vector<char>> recursive;
	vector<vector<char>> mundane;
};

R parse_room(Room& room) {
	uint32_t H = room.recursive().lines.size();
	uint32_t W = room.recursive().lines[0].data.size();
	vector<vector<char>> recursive(H, vector<char>(W));
	vector<vector<char>> mundane(H, vector<char>(W));
	for (uint32_t r=0;r<H;++r) {
		for (uint32_t c=0;c<W;++c) {
			recursive[r][c] = room.recursive().lines[r].data[c];
			mundane[r][c] = room.mundane().lines[r].data[c];
		}
	}
	return R{
		std::move(recursive),
		std::move(mundane),
	};
}

vector<vector<char>> expand(unordered_map<char, R>& rooms, char id, uint32_t cnt = 1) {
	vector<vector<char>> ret = rooms[id].recursive;
	uint32_t H = ret.size();
	uint32_t W = ret[0].size();
	while(cnt > 0) {
		vector<vector<char>> gr(ret.size()*H, vector<char>(ret[0].size()*W));
		for (uint32_t r=0;r<ret.size();++r) {
			for(uint32_t c=0;c<ret[0].size();++c) {
				R& room = rooms[ret[r][c]];
				for (uint32_t rr=0;rr<H;rr++) {
					for (uint32_t cc=0;cc<W;++cc) {
						if (cnt == 1) {
							gr[r*H+rr][c*W+cc] = room.mundane[rr][cc];
						} else {
							gr[r*H+rr][c*W+cc] = room.recursive[rr][cc];
						}
					}
				}
			}
		}
		--cnt;
		ret = std::move(gr);
	}
	return ret;
}

struct Pos {
	int64_t r,c;
};

vector<vector<uint32_t>> find_paths(vector<vector<char>>& grid, Pos p) {
	uint32_t H = grid.size();
	uint32_t W = grid[0].size();
	uint32_t MAX = 1000000000;

	vector<vector<uint32_t>> scores(H, vector<uint32_t>(W, MAX));
	queue<pair<Pos, uint32_t>> q;
	q.push({p, 0});

	while(!q.empty()) {
		auto [pos, score] = q.front();
		q.pop();

		auto [r,c] = pos;
		if (r < 0 || r >= H || c < 0 || c >= W) continue;
		if (grid[r][c] == '#') continue;
		if (scores[r][c] <= score) continue;

		scores[r][c] = score;
		q.push({Pos{r+1,c}, score+1});
		q.push({Pos{r-1,c}, score+1});
		q.push({Pos{r,c+1}, score+1});
		q.push({Pos{r,c-1}, score+1});
	}

	return scores;
}

uint64_t hash_pos(Pos p) {
	return p.r*1000 + p.c;
}

uint64_t H;
uint64_t W;

uint64_t INF = 10000000000000000ull;

vector<pair<Pos, uint64_t>> calc_req_scores(
	unordered_map<char, R>& rooms,
	unordered_map<char, unordered_map<uint64_t, unordered_map<uint64_t, vector<pair<Pos, uint64_t>>>>>& cache,
	int64_t TILE_H, int64_t TILE_W,
	int64_t r, int64_t c,
	int64_t row, int64_t col,
	char room_id
) {
	vector<pair<Pos, uint64_t>> ret;
	queue<tuple<Pos, Pos, uint64_t>> q;
	vector<vector<unordered_map<uint64_t, unordered_map<uint64_t, optional<uint64_t>>>>> scores(H, vector<unordered_map<uint64_t, unordered_map<uint64_t, optional<uint64_t>>>>(W));

	vector<vector<char>>& grid = rooms[room_id].recursive;
	q.push({Pos{r,c}, Pos{row, col}, 0});

	while(!q.empty()) {
		auto [gpos, pos, score] = q.front();
		q.pop();

		optional<uint64_t>& opval = scores[gpos.r][gpos.c][pos.r][pos.c];
		if (opval && *opval <= score) continue;
		
		opval = score;
		char cur_room = grid[gpos.r][gpos.c];

		vector<pair<Pos, uint64_t>>& vec = cache[cur_room][pos.r][pos.c];
		for (auto& [lpos, lscore] : vec) {
			int64_t i_r = 0;
			int64_t i_c = 0;
			int64_t n_r = gpos.r;
			int64_t n_c = gpos.c;
			uint64_t new_score = score + lscore;
			if (lpos.r == 0) {
				// up
				i_r = -1;
			} else if (lpos.r == TILE_H-1) {
				// down
				i_r = 1;
			} else if (lpos.c == 0) {
				// left
				i_c = -1;
			} else if (lpos.c == TILE_W-1) {
				// right
				i_c = 1;
			} else {
				assert(false);
			}
			n_r += i_r;
			n_c += i_c;
			if (n_r < 0 || n_r >= H || n_c < 0 || n_c >= W) {
				ret.push_back({Pos{gpos.r*TILE_H+lpos.r, gpos.c*TILE_W+lpos.c}, new_score});
				continue;
			}

			q.push({Pos{n_r, n_c}, Pos{(lpos.r + i_r + TILE_H)%TILE_H, (lpos.c + i_c + TILE_W)%TILE_W}, new_score+1});
		}
	}
	return ret;
}

auto first() {
	unordered_map<char, R> rooms;
	unordered_map<char, vector<vector<char>>> cached_rooms;

	for (auto& room : input.rooms) {
		rooms[room.id()] = parse_room(room);
		H = rooms[room.id()].recursive.size();
		W = rooms[room.id()].recursive[0].size();
	}

	unordered_map<char, unordered_map<uint64_t, unordered_map<uint64_t, vector<pair<Pos, uint64_t>>>>> cache;

	for (auto& [id, room] : rooms) {
		vector<vector<char>> expanded = expand(rooms, id, 1);
		cached_rooms[id] = expanded;

		int64_t H = expanded.size();
		int64_t W = expanded[0].size();

		vector<Pos> enters;
		for (int64_t r=0;r<H;r++) {
			for (int64_t c=0;c<W;c++) {
				if (r != 0 && c != 0 && r != H-1 && c != W-1) continue;
				if (expanded[r][c] == '.') enters.push_back(Pos{r,c});
			}
		}

		for (uint32_t i=0;i<enters.size();++i) {
			Pos p = enters[i];

			vector<vector<uint32_t>> paths = find_paths(expanded, p);

			vector<pair<Pos, uint64_t>> exits;
			for (uint32_t j=0;j<enters.size();++j) {
				auto [r,c] = enters[j];
				if (j != i && paths[r][c] < 1000000) {
					exits.push_back({Pos{r,c}, paths[r][c]});
				}
			}

			if (exits.size()) {
				cache[id][p.r][p.c] = std::move(exits);
			}
		}
	}

	uint64_t MAX_H = H*H;
	uint64_t MAX_W = W*W;
	for (uint32_t i=0;i<8;i++) {
		unordered_map<char, unordered_map<uint64_t, unordered_map<uint64_t, vector<pair<Pos, uint64_t>>>>> new_cache;

		uint64_t TILE_H = MAX_H;
		uint64_t TILE_W = MAX_W;
		MAX_H *= H;
		MAX_W *= W;

		for (auto& [id, room] : rooms) {
			vector<vector<char>>& grid = room.recursive;
			
			for(uint32_t r=0;r<H;r++) {
				for (uint32_t c=0;c<W;c++) {
					uint64_t O_R = r*TILE_H;
					uint64_t O_C = c*TILE_W;
					if (r != 0 && r != H-1 && c!=0 && c!= W-1) continue;
					char s_room = grid[r][c];

					for (auto& [row, item] : cache[s_room]) {
						for (auto& [col, vec] : item) {
							if ( 
								(r == 0 && row == 0)
								|| (c == 0 && col == 0)
								|| (r == H-1 && row == TILE_H-1)
								|| (c == W-1 && col == TILE_W-1) 
							) {
								vector<pair<Pos, uint64_t>> scores = calc_req_scores(
									rooms,
									cache,
									TILE_H, TILE_W,
									r,c,
									row, col,
									id
								);

								for (auto& [rpos, rscore] : scores) {
									new_cache[id][O_R+row][O_C+col].push_back({rpos, rscore});
								}								
							}
						}
					}
				}
			}
		}

		cache = std::move(new_cache);
	}

	for (auto& [row, item] : cache['T']) {
		for (auto& [col, arr] : item) {
			if (col != 0) continue;
			for (auto& [pos, score] : arr) {
				if (pos.c != MAX_W-1) continue;
				return score;
			}
		}
	}
	
	return 0ul;
}

auto second() {
	return 0;
}

int main() {
	println("First: {}", first());
	println("Second: {}", second());
	return 0;
}
