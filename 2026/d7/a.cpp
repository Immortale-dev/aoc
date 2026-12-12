#include <bits/stdc++.h>
#include <cassert>
#include "../helpers/parser.h"

using namespace std;
using ll = long long int;

//=======================================//

DEFINE_PARSE_INTERFACE(Dep) {
	PARSE_SETUP;
	PARSE(std::string) key = SINGLE();
	SKIP(std::string) = SINGLE();
	PARSE(char) other = UNTIL('\n');
};

DEFINE_PARSE_INTERFACE(Input) {
	PARSE_SETUP;
	PARSE(Dep) deps = UNTIL_END();
};

Input input(std::cin);

vector<string_view> split_str(string_view str, string_view spl) {
	vector<string_view> ret;
	size_t pos = 0;
	while(pos < str.size()) {
		size_t next = str.find(spl, pos);
		if (next == string::npos) {
			next = str.size();
		}
		ret.push_back(str.substr(pos, next-pos));
		pos = next+1;
	}
	return ret;
}

enum class DefType { UNKNOWN=0, AT=1, FROM=2, BETWEEN=3, BEFORE=4, AFTER=5, };

struct Def {
	DefType type;
	string_view name;
	int32_t r = 0;
	int32_t c = 0;
	string_view dep1 = {};
	string_view dep2 = {};
};

unordered_map<string, vector<Def>> parse_defs(span<Dep> deps) {
	unordered_map<string, vector<Def>> ret;
	for (Dep& d : deps) {
		string_view key = d.key();
		string_view other = string_view(d.other.begin()+1, d.other.end());
		vector<string_view> others = split_str(other, " ");
		if (others.front() == "at") {
			auto nums = split_str(others[1], ",");
			string n1s(nums[0]);
			string n2s(nums[1]);
			int32_t n1 = stoi(n1s);
			int32_t n2 = stoi(n2s);
			ret[string(key)].push_back(Def{
				.type = DefType::AT,
				.name = key,
				.r=n1,
				.c=n2,
			});
			continue;
		}
		if (others.front() == "between") {
			ret[string(key)].push_back(Def{
				.type = DefType::BETWEEN,
				.name = key,
				.dep1 = others[1],
				.dep2 = others[3],
			});
			continue;
		}
		auto nums = split_str(others[0], ",");
		string s1n(nums[0]);
		string s2n(nums[1]);
		int32_t n1 = stoi(s1n);
		int32_t n2 = stoi(s2n);
		ret[string(key)].push_back(Def{
			.type = DefType::FROM,
			.name = key,
			.r = n1,
			.c = n2,
			.dep1 = others[2],
		});
	}
	return ret;
}

struct Pos {
	int32_t r,c;
};

struct FPos {
	double r,c;
};

Pos calc(string name, unordered_map<string, vector<Def>>& defs, unordered_map<string, Pos>& dp, unordered_set<string>& visited) {
	if (dp.contains(name)) return dp[name];
	visited.insert(name);
	vector<Def>& vec = defs[name];

	Pos ret;
	bool yay = false;
	for (Def& def : vec) {
		if (def.type == DefType::AT) {
			ret = Pos{def.r, def.c};
			yay = true;
			break;
		}
		if (def.type == DefType::BETWEEN) {
			if (visited.contains(string(def.dep1)) || visited.contains(string(def.dep2))) continue;
			Pos p1 = calc(string(def.dep1), defs, dp, visited);
			Pos p2 = calc(string(def.dep2), defs, dp, visited);
			ret.r = (p1.r + p2.r) / 2;
			ret.c = (p1.c + p2.c) / 2;
			yay = true;
			break;
		} 
		if (def.type == DefType::FROM) {
			if (visited.contains(string(def.dep1))) continue;
			Pos p = calc(string(def.dep1), defs, dp, visited);
			ret = {p.r + def.r, p.c + def.c};
			yay = true;
			break;
		}
	}
	if (!yay) {
		unreachable();
	}

	dp[string(name)] = ret;
	return ret;
}

auto first() {
	unordered_map<string, vector<Def>> defs = parse_defs(span(input.deps.begin(), input.deps.end()));
	unordered_map<string, Pos> dp;
	unordered_set<string> visited;

	Pos p = calc("SHOVEL", defs, dp, visited);

	return format("{},{}", p.r, p.c);
}

string dcu_get(unordered_map<string, string>& dcu, string k) {
	string kk = dcu[k];
	if (kk == k) return k;
	return dcu[k] = dcu_get(dcu, kk);
}

void dcu_add(unordered_map<string, string>& dcu, string k1, string k2) {
	string kk1 = dcu_get(dcu, k1);
	string kk2 = dcu_get(dcu, k2);
	dcu[kk1] = kk2;
}

void solve_gauss(vector<vector<double>>& mat, vector<FPos>& res) {
	uint32_t cols = mat[0].size();
	uint32_t rows = mat.size();
	uint32_t row = 0;
	for (uint32_t c = 0;c<cols;c++) {
		bool found = false;
		if (row >= rows) break;
		for (uint32_t r=row;r<rows;r++) {
			if (mat[r][c] != 0) {
				found = true;
				if (r != row) {
					swap(mat[row], mat[r]);
					swap(res[row], res[r]);
				}
				break;
			}
		}
		if (!found) {
			continue;
		}

		double div = mat[row][c];
		assert(div != 0);
		for (uint32_t i=0;i<cols;i++) {
			mat[row][i] /= div;				
		}
		res[row].r /= div;
		res[row].c /= div;
		for (uint32_t r=0;r<rows;r++) {
			if (mat[r][c] == 0 || r == row) continue;
			double mult = mat[r][c];
			for (uint32_t j=0;j<cols;j++) {
				mat[r][j] -= mat[row][j] * mult;
			}
			res[r].r -= res[row].r * mult;
			res[r].c -= res[row].c * mult;
			assert(mat[r][c] == 0);
		}
		++row;
	}
}

auto second() {
	unordered_map<string, vector<Def>> defs = parse_defs(span(input.deps.begin(), input.deps.end()));
	unordered_set<string> nodes;

	for (auto& [key, vec] : defs) {
		nodes.insert(string(key));
		for (Def& d : vec) {
			nodes.insert(string(d.name));
			if (d.type == DefType::FROM) {
				nodes.insert(string(d.dep1));
			} else if (d.type == DefType::BETWEEN) {
				nodes.insert(string(d.dep1));
				nodes.insert(string(d.dep2));
			}
		}
	}

	unordered_map<string, string> dcu;
	for (const string& s : nodes) {
		dcu[s] = s;
	}
	for (auto& [key, vec] : defs) {
		for (Def& d : vec) {
			if (d.type == DefType::FROM) {
				dcu_add(dcu, string(d.name), string(d.dep1));
			} else if (d.type == DefType::BETWEEN) {
				dcu_add(dcu, string(d.name), string(d.dep1));
				dcu_add(dcu, string(d.name), string(d.dep2));
			}
		}
	}

	unordered_map<string, uint32_t> indexes;
	uint32_t cols_size = 0;
	for (const string& s : nodes) {
		if (dcu_get(dcu, string(s)) == dcu_get(dcu, string("X"))) {
			indexes[string(s)] = cols_size++;
		}
	}

	vector<vector<double>> mat;
	vector<FPos> res;

	uint32_t rows_size = 0;
	for (auto& [key, vec] : defs) {
		if (!indexes.contains(string(key))) continue;
		for (Def& d : vec) {
			if (d.type == DefType::AT) {
				vector<double> row(cols_size);
				row[indexes[string(d.name)]] = 1;
				mat.push_back(move(row));
				res.push_back(FPos{(double)d.r, (double)d.c});
				++rows_size;
			} else if (d.type == DefType::FROM) {
				vector<double> row(cols_size);
				row[indexes[string(d.name)]] = 1;
				row[indexes[string(d.dep1)]] = -1;
				mat.push_back(move(row));
				res.push_back(FPos{(double)d.r, (double)d.c});
				++rows_size;
			} else if (d.type == DefType::BETWEEN) {
				vector<double> row(cols_size);
				row[indexes[string(d.name)]] = 2;
				row[indexes[string(d.dep1)]] = -1;
				row[indexes[string(d.dep2)]] = -1;
				mat.push_back(move(row));
				res.push_back(FPos{0,0});
				++rows_size;
			}
		}
	}

	for (uint32_t r=0;r<mat.size();r++) {
		for (uint32_t c=0;c<mat[0].size();c++) {
			cout << mat[r][c] << " ";
		}
		cout << endl;
	}

	for (auto& r : res) {
		cout << r.r << ";" << r.c << endl;
	}

	solve_gauss(mat, res);

	uint32_t xit = indexes["X"];
	println("XIT: {}", xit);

	FPos ret = {0,0};

	for (uint32_t i=0;i<rows_size;i++) {
		if (mat[i][xit] == 1) {
			ret = res[i];
		}
	}

	return format("{},{}", ret.r, ret.c);
}

int main() {
	println("First: {}", first());
	println("Second: {}", second());
	return 0;
}
