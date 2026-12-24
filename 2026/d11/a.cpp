#include <bits/stdc++.h>
#include <cassert>
#include "../helpers/parser.h"

using namespace std;
using ll = long long int;

//=======================================//

DEFINE_PARSE_INTERFACE(Line) {
	PARSE_SETUP;
	SKIP(string) = SINGLE("acc");
	SKIP(string) = SINGLE("=");
	PARSE(char) data = THROUGH_LINE();
};

DEFINE_PARSE_INTERFACE(Input) {
	PARSE_SETUP;
	PARSE(Line) lines = UNTIL_END();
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

enum class ConditionType { NONE=0, GREATER=1, LESS=2, };
enum class Type { ADD=0, SUBTRACT=1, };
struct Command {
	Type type;
	ConditionType condition_type;
	int64_t value;
	int64_t condition_value;
};

template <>
struct std::formatter<Command> : std::formatter<std::string> {
  auto format(const Command& p, format_context& ctx) const {
    return formatter<string>::format(
      std::format("[{}, {}, {}, {}]", (int)p.type, p.value, (int)p.condition_type, p.condition_value), ctx);
  }
};

Command parse_command(Line& line) {
	string_view data(line.data.begin()+1, line.data.end());
	auto arr = split_str(data, " ");
	Command ret{
		.condition_type = ConditionType::NONE,
		.condition_value = 0,
	};
	if (arr[0] == "acc") {
		ret.type = Type::ADD;
		string s(arr[2]);
		ret.value = stoll(s);
	} else {
		ret.type = Type::SUBTRACT;
		string s(arr[0]);
		ret.value = stoll(s);
	}
	if (arr.size() > 3) {
		if (arr[5] == ">") {
			ret.condition_type = ConditionType::GREATER;
		} else {
			ret.condition_type = ConditionType::LESS;
		}
		string s(arr[6]);
		ret.condition_value = stoll(s);
	}
	return ret;
}

struct Executor {
	Executor(int64_t val) : acc(val) {}

	int64_t execute(Command& c) {
		if (
			(c.condition_type == ConditionType::GREATER && acc <= c.condition_value)
			|| (c.condition_type == ConditionType::LESS && acc >= c.condition_value)
		) return acc;

		if (c.type == Type::ADD) {
			acc = acc + c.value;
		} else {
			acc = c.value - acc;
		}
		return acc;
	}

	int64_t acc = 0;
};

struct Val {
	static const int64_t MAX_VAL = 1ll << 60;
	static const int64_t MIN_VAL = - MAX_VAL;

	int64_t val;

	bool is_min() const { return val == MIN_VAL; }
	bool is_max() const { return val == MAX_VAL; }

	Val operator + (Val v) const {
		if (is_min() || is_max()) return *this;
		if (v.is_min() || v.is_max()) return v;
		return {this->val + v.val};
	}
	Val operator - (Val v) const {
		if (is_min() || is_max()) return *this;
		if (v.is_min() || v.is_max()) return Val{-v.val};
		return {this->val - v.val};
	}
	bool operator < (const Val& other) const {
		return val < other.val;
	}
	bool operator <= (const Val& other) const {
		return val <= other.val;
	}
	bool operator > (const Val& other) const {
		return val > other.val;
	}
	bool operator >= (const Val& other) const {
		return val >= other.val;
	}
	bool operator == (const Val& other) const {
		return val == other.val;
	}

	static Val min() {
		return Val{MIN_VAL};
	}
	static Val max() {
		return Val{MAX_VAL};
	}
	static Val from(int64_t val) {
		return Val{val};
	}
};

struct Range {
	Val begin;
	Val end;
	uint64_t count;

	bool contains(Val v) const {
		return v >= begin && v < end;
	}

	bool operator < (const Range& other) const {
		return begin < other.begin;
	}

	Val size() {
		return end - begin;
	}

	Range intersection(Range other) {
		if (end <= other.begin || other.end <= begin) return {Val::from(0), Val::from(0), 0};
		return Range{
			Val::from(max(begin.val, other.begin.val)),
			Val::from(min(end.val, other.end.val)),
			count + other.count,
		};
	}
};

template <>
struct std::formatter<Range> : std::formatter<std::string> {
  auto format(const Range& p, format_context& ctx) const {
  	string b,e;
  	if (p.begin.is_min()) {
  		b = "-INF";
  	} else if (p.begin.is_max()) {
  		b = "INF";
  	} else {
  		b = to_string(p.begin.val);
  	}
  	if (p.end.is_min()) {
  		e = "-INF";
  	} else if (p.end.is_max()) {
  		e = "INF";
  	} else {
  		e = to_string(p.end.val);
  	}
    return formatter<string>::format(
      std::format("[{};{}:{}]", b, e, p.count), ctx);
  }
};

struct RExecutor {
	void execute(Command& c) {
		set<Range> ret;

		for (Range r : ranges) {
			if (c.condition_type == ConditionType::NONE) {
				insert_range(ret, apply_command(r, c));
			} else if (c.condition_type == ConditionType::GREATER) {
				Val v = Val::from(c.condition_value+1);
				if (r.contains(v)) {
					Range ro = r;
					ro.end = v;
					r.begin = v;
					if (ro.size() != Val::from(0)) {
						insert_range(ret, ro);
					}
				}
				if (r.begin >= v) {
					r = apply_command(r,c);
				}
				insert_range(ret, r);
			} else { // LESS
				// println("LESS");
				Val v = Val::from(c.condition_value);
				if (r.contains(v)) {
					// println("CONTAINS!");
					Range ro = r;
					ro.begin = v;
					r.end = v;
					insert_range(ret, ro);
				}
				if (r.begin < v) {
					r = apply_command(r,c);
				}
				if (r.size() != Val::from(0)) {
					insert_range(ret, r);
				}
			}
		}

		ranges = move(ret);
	}

	void insert_range(set<Range>& s, Range r) {
		vector<Range> inserts;
		for (const Range& ccr : s) {
			Range& cr = const_cast<Range&>(ccr);
			Range inter = cr.intersection(r);
			if (inter.size() == Val::from(0)) {
				continue;
			}
			if (inter.begin > r.begin) {
				inserts.push_back(Range{r.begin, inter.begin, r.count});
			}
			r.begin = inter.end;

			Range orange = cr;
			if (cr.begin < inter.begin) {
				cr.end = inter.begin;
				inserts.push_back(inter);
			} else {
				assert(cr.begin == inter.begin);
				cr.end = inter.end;
				cr.count = inter.count;
			}
			if (orange.end > inter.end) {
				inserts.push_back(Range{inter.end, orange.end, orange.count});
			}
		}
		if (r.size() != Val::from(0)) {
			inserts.push_back(r);
		}
		for (Range& ir : inserts) {
			s.insert(ir);
		}
	}

	Range apply_command(Range r, Command& c) {
		Range ret = r;
		if (c.type == Type::ADD) {
			ret.begin = r.begin + Val::from(c.value);
			ret.end = r.end + Val::from(c.value);
		} else {
			ret.end = Val::from(c.value+1) - r.begin;
			ret.begin = Val::from(c.value+1) - r.end;
		}
		return ret;
	}

	set<Range> ranges{ Range{Val::min(), Val::max(), 1} };
};

auto first() {
	vector<Command> commands;
	for (Line& line : input.lines) {
		commands.push_back(parse_command(line));
	}

	Executor e(2026);
	int64_t ret;
	for (Command& c : commands) {
		ret = e.execute(c);
	}

	return ret;
}

auto second() {
	vector<Command> commands;
	for (Line& line : input.lines) {
		commands.push_back(parse_command(line));
	}

	RExecutor e;
	for (Command& c : commands) {
		e.execute(c);
	}

	for (const Range& r : e.ranges) {
		// println("R: {}",r);
		if (r.contains(Val::from(2026))) {
			return r.count;
		}
	}
	// println("======");

	return 0ul;
}

int main() {
	println("First: {}", first());
	println("Second: {}", second());
	return 0;
}
