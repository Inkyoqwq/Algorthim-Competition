#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class Hash
{
private:
	using ull = unsigned long long;
	int n;
	ull base = 167, hmod = 998244353;
	vector <ull> hs, rhs, p;
public:
	Hash() {}
	Hash(string s){
		init(s);
	};
	Hash(string s, ull a, ull b){
		base = a, hmod = b;
		init(s);
	}
	void init(string s){
		n = s.size();
		s = " " + s;
		hs.resize(n + 1), rhs.resize(n + 1), p.resize(n + 1);
		p[0] = 1;
		for(int i = 1; i <= n; i ++) hs[i] = (hs[i - 1] * base + s[i]) % hmod;
		for(int i = 1, j = n; i <= n; i ++, j --) rhs[i] = (rhs[i - 1] * base + s[j]) % hmod;
		for(int i = 1; i <= n; i ++) p[i] = p[i - 1] * base % hmod;	
	}
	ull hs_get(int l, int r){
		return (hs[r] + hmod - hs[l - 1] * p[r - l + 1] % hmod) % hmod;
	}
	ull rhs_get(int l, int r){
		int tl = n - r + 1, tr = n - l + 1;
		return (rhs[tr] + hmod - rhs[tl - 1] * p[tr - tl + 1] % hmod) % hmod;
	}
	bool ispal(int l, int r){
		return hs_get(l, r) == rhs_get(l, r);
	}
};

void solve()
{
	int n, m; cin >> n >> m;
	string s; cin >> s;
	Hash hs(s);
	for(int i = 1; i <= m; i ++){
		int l, r; cin >> l >> r;
//		cout << (hs.ispal(l, r) ? "Yes" : "No") << endl;
		cout << hs.hs_get(l, r) << ' ' << hs.rhs_get(l, r) << endl;
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	
	int t = 1;
	//cin >> t; 
	while(t --) solve();
	
	return 0;
}
/*
7 3
abacaba
1 3
1 5
1 7
 */
