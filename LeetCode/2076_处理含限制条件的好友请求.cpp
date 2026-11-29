// 2076_处理含限制条件的好友请求.cpp
#include "stdafx.h"
ustd

class Dsu
{
public:
	explicit Dsu(const int size) : pa(size), size(size, 1) {
		iota(pa.begin(), pa.end(), 0);
	}

	int find(const int x) {
		if (pa[x] == x) {
			return x;
		}
		return pa[x] == x ? x : modify(pa, x, find(pa[x]));
	}

	void unite(int x, int y) {
		x = find(x);
		y = find(y);
		if (x == y) return;
		if (size[x] < size[y]) swap(x, y);
		modify(pa, y, x);
		modify(size, x, size[x] + size[y]);
	}

private:
	vector<int> pa, size;
	
	struct Operation {
		vector<int>& vec;
		size_t index;
		int originValue;
		int newValue;
	};
	vector<Operation> history;

	int& modify(vector<int>& vec, size_t index, int value) {
		Operation operation = {
			.vec = vec,
			.index = index,
			.originValue = vec[index],
			.newValue = value
		};
		history.emplace_back(std::move(operation));
		return vec[index] = value;
	}

	void edit() {
		if (!history.empty()) {
			throw std::runtime_error("Please commit or cancel the previous session.");
		}
	}

	void commit() {
		history.clear();
	}

	void revert() {
		while (!history.empty()) {
			Operation operation = history.back();
			history.pop_back();
			operation.vec[operation.index] = operation.originValue;
		}
	}

	friend struct Session;
};

struct Session {
public:
	Session(Dsu& dsu) : dsu(dsu) {
		dsu.edit();
	}
	~Session() {
		dsu.revert();
	}
	void commit() {
		dsu.commit();
	}
	void revert() {
		dsu.revert();
	}

private:
	Dsu& dsu;
};

class Solution {
public:
	vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
		Dsu dsu(n);
		vector<bool> result(requests.size(), true);
		for (size_t i = 0, n = requests.size(); i < n; i++) {
			const int u = requests[i][0], v = requests[i][1];
			Session session(dsu);
			dsu.unite(u, v);
			for (const vector<int>& restriction : restrictions) {
				const int x = restriction[0], y = restriction[1];
				if (dsu.find(x) == dsu.find(y)) {
					session.revert();
					result[i] = false;
					break;
				}
			}
			session.commit();
		}
		return result;
	}
};
