#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

void solve()
{
	int t; cin >> t;
	vector <pair <int, int> > p;
	for(int i = 2; i <= sqrt(t); i ++){
		int cnt = 0;
		if(t % i == 0){
			while(t % i == 0){
				cnt ++;
				t /= i;
			}
			p.push_back({i, cnt});
		}
	}
//	for(auto [pri, cnt] : p) cout << pri << ' ' << cnt << endl;
	if(t > 1) p.push_back({t, 1});
	
	vector <int> d;
	for(auto [pri, cnt] : p){
		vector <int> tmp;
		int cur = 1;
		for(int i = 1; i <= cnt; i ++){
			cur = cur * pri;
			tmp.push_back(cur);
			for(int e : d) tmp.push_back(cur * e);
		}
		d.insert(d.end(), tmp.begin(), tmp.end());
	}
	d.push_back(1);
	sort(d.begin(), d.end());
	
	for(int e : d) cout << e << ' ';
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
