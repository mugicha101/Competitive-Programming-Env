#include <stdint.h>
#include <random>
#include <unordered_map>
#include <chrono>

using namespace std;
using ull = uint64_t;
using ll = int64_t;

// STANDARD STRING HASH
ull seed;
hash<std::string> hasher;
unordered_map<ull, string> col;

// set seed
void shseed() {
	mt19937_64 rng(time(0));
	seed = rng();
}

// hash string
ull sh(const string &s) {
	ull h = 3ULL | (seed ^ (ull)hasher(s));
    
    // uncomment to check for collisions
    // auto it = col.find(h);
    // if (it == col.end()) col[h] = s;
    // else assert(it->second == s);
	
    return h;
}

// ROLLING STRING HASH

// rolling prefix hash
// https://codeforces.com/blog/entry/60445
// rh_p(true) to reroll p in case of collisions
const ull HASH_MOD = 1000000007;
ull rh_p(bool reseed = false) {
	static mt19937_64 rng(chrono::high_resolution_clock::now().time_since_epoch().count());
	static ull p = 0;
	if (!p || reseed) {
		p = uniform_int_distribution<ull>(256, HASH_MOD-2)(rng);
	}
	return p;
};

// push back
ull rh_push(ull hash, ull c) {
	return (hash * rh_p() + c) % HASH_MOD;
};

// pop back
ull rh_pop(ull hash, ull c) {
	ull p = rh_p();
	static ull lastP = 0;
	static ull invP = 0;
	if (p != lastP) { // invmod
		lastP = p;
		invP = 1;
		ull ex = HASH_MOD-2;
		while (ex > 0) {
			if ((ex & 1) == 1) {
				invP = (invP * p) % HASH_MOD;
			}
			p = (p * p) % HASH_MOD;
			ex >>= 1;
		}
	}
	return ((hash + HASH_MOD - c) * invP) % HASH_MOD;
}

// SUFFIX ARRAY

// suffix array on hash type
using h_t = ull;
typedef pair<ll, int> pli;
using vi = vector<int>;
struct SuffixArray {
	vi a;
	vector<h_t> s;
	SuffixArray(const vector<h_t>& _s) : s(_s) {
        s.push_back(0);
		int N = sz(s);
		vector<pli> b(N);
		a.resize(N);
		for(int i = 0; i < N; ++i) {
			b[i].first = s[i];
			b[i].second = i;
		}

		int q = 8;
		while ((1 << q) < N) q++;
		for (int moc = 0;; moc++) {
			sort(all(b)); // sort(all(b)) can be used as well
			a[b[0].second] = 0;
			for(int i = 1; i < N; ++i)
				a[b[i].second] = a[b[i - 1].second] +
					(b[i - 1].first != b[i].first);

			if ((1 << moc) >= N) break;
			for (int i = 0; i < N; ++i) {
				b[i].first = (ll)a[i] << q;
				if (i + (1 << moc) < N)
					b[i].first += a[i + (1 << moc)];
				b[i].second = i;
			}
		}
		for(int i = 0; i < sz(a); ++i) a[i] = b[i].second;
	}
	vi lcp() {
		// longest common prefixes: res[i] = lcp(a[i], a[i-1])
		int n = sz(a), h = 0;
		vi inv(n), res(n);
		for (int i = 0; i < n; ++i) inv[a[i]] = i;
		for (int i = 0; i < n; ++i) if (inv[i] > 0) {
			int p0 = a[inv[i] - 1];
            while (s[i + h] == s[p0 + h]) h++;
			res[inv[i]] = h;
			if(h > 0) h--;
		}
		return res;
	}
};