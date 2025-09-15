#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 3000060
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n;
int son[maxn][66], cnt[maxn], idx;

void clean()
{
	for(int i = 0; i <= idx; i ++)
		for(int j = 0; j < 65; j ++) son[i][j] = 0;
	for(int i = 0; i <= idx; i ++) cnt[i] = 0;
	idx = 0;
}

int getnum(char ch)
{
	if(ch >= 'A' && ch <= 'Z') return ch - 'A';
	else if(ch >= 'a' && ch <= 'z') return ch - 'a' + 26;
	else return ch - '0' + 52;
}

void ins(string s)
{
	int p = 0;
	for(int i = 0; i < s.length(); i ++){
		int u = getnum(s[i]);
		if(!son[p][u]) son[p][u] = ++ idx;
		p = son[p][u];
		cnt[p] ++;
	}
}

int query(string s)
{
	int p = 0;
	for(int i = 0; i < s.length(); i ++){
		int u = getnum(s[i]);
		if(!son[p][u]) return 0;
		p = son[p][u];
	}
	return cnt[p];
}

void solve()
{
	int n, m; cin >> n >> m;
	for(int i = 1; i <= n; i ++){
		string s; cin >> s;
		ins(s);
	}
	for(int i = 1; i <= m; i ++){
		string s; cin >> s;
		cout << query(s) << endl;
	}
	clean();
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	
	int t = 1;
	cin >> t; 
	while(t --) solve();
	
	return 0;
}
