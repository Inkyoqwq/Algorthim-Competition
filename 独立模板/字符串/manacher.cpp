#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class manacher
{
private:
	int n;
public:
	vi dp1, dp2;
	manacher (){};
	manacher (string s){
		init(s);
	}
	void init(string s){
		n = s.size();
		s = " " + s;
		dp1.resize(n + 1), dp2.resize(n + 1);
		for(int i = 1, l = 0, r = -1; i <= n; i ++){
			int k = (i > r) ? 1 : min(dp1[l + r - i], r - i + 1);
			while(i - k > 0 && i + k <= n && s[i - k] == s[i + k]) k ++;
			dp1[i] = k --;
			if(i + k > r) r = i + k, l = i - k;
		}
		for(int i = 1, l = 0, r = -1; i <= n; i ++){
			int k = (i > r) ? 0 : min(dp2[l + r - i + 1], r - i + 1);
			while(i - k - 1 > 0 && i + k <= n && s[i - k - 1] == s[i + k]) k ++;
			dp2[i] = k --;
			if(i + k > r) r = i + k, l = i - k - 1;
		}
	}
	bool isp(int l, int r){
		int len = r - l + 1;
		if(len & 1) return dp1[l + r >> 1] * 2 - 1 >= len;
		else return dp2[l + r + 1 >> 1] * 2 >= len;
	}
	int maxlen(){
		int ret = 0;
		for(int i = 1; i <= n; i ++) ret = max({ret, dp1[i] * 2 - 1, dp2[i] * 2});
		return ret;
	}
};

void solve()
{
	int n, m; cin >> n >> m;
	string s; cin >> s;
	manacher mc(s);
	for(int i = 1; i <= m; i ++){
		int l, r; cin >> l >> r;
		cout << (mc.isp(l, r) ? "Yes\n" : "No\n");
	}
	cout << mc.maxlen() << endl;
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
