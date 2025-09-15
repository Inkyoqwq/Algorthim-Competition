#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class HamelBasis{
private:
	vector <ll> p, d;
	int n, cnt;
	bool zero;
public:
	HamelBasis (){}
	HamelBasis (int _n){
		n = _n;
		init(n);
	}
	void init(int n){
		zero = false;
		p.assign(n + 1, 0);
	}
	void ins(ll x){
		for(int i = n; ~i; i --){
			if(x & (1ll << i)){
				if(!p[i]) {p[i] = x; return;}
				else x ^= p[i];
			}
		}
		zero = true;
	}
	bool check(ll x){
		if(!x) return zero;
		for(int i = n; ~i; i --){
			if(x & (1ll << i)){
				if(!p[i]) return false;
				x ^= p[i];
			}
		}
		return true;
	}
	ll qmax(){
		ll ret = 0;
		for(int i = n; ~i; i --){
			ret = max(ret, ret ^ p[i]);
		}
		return ret;
	}
	ll qmin(){
		if(zero) return 0;
		for(int i = 0; i <= n; i ++){
			if(p[i]) return p[i];
		}
		assert(0);
	}
	void rebuild(){
		for(int i = n; ~i; i --){
			for(int j = i - 1; ~j; j --){
				if(p[i] & (1ll << j)) p[i] ^= p[j];
			}
		}
		for(int i = 0; i <= n; i ++){
			if(p[i]) d.push_back(p[i]);
		}
		cnt = d.size();
	}
	ll kth(ll k){
		if(zero) k --;
		if(k >= (1ll << cnt)) return -1;
		ll ret = 0;
		for(int i = 0; i < cnt; i ++){
			if(k & (1ll << i)) ret ^= d[i];
		}
		return ret;
	}
};

void solve()
{
	int n; cin >> n;
	HamelBasis base(60);
	for(int i = 1; i <= n; i ++){
		ll x; cin >> x;
		base.ins(x);
	}
	cout << base.qmax() << endl;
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
