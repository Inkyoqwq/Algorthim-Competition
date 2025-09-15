#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 505
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, m, e;
bool mp[maxn][maxn];
int p[maxn];
bool vis[maxn];

bool match(int i)
{
	for(int j = 1; j <= m; j ++){
		if(mp[i][j] && !vis[j]){
			vis[j] = true;
			if(p[j] == 0 || match(p[j])){
				p[j] = i;
				return true;
			}
		}
	}
	return false;
}

void solve()
{
	cin >> n >> m >> e;
	for(int i = 1; i <= e; i ++){
		int u, v; cin >> u >> v;
		mp[u][v] = true;
	}
	int cnt = 0;
	for(int i = 1; i <= n; i ++){
		memset(vis, false, sizeof(vis));
		if(match(i)) cnt ++;
	}
	cout << cnt;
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
