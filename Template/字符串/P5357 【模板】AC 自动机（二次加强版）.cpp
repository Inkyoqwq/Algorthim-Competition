#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n;
int son[maxn][26], fail[maxn], ed[maxn], vis[maxn], idg[maxn], idx;
int ans[maxn], mp[maxn];

void add_trie(string s, int id)
{
	int nw = 0;
	for(int i = 0; i < s.length(); i ++){
		int ch = s[i] - 'a';
		if(!son[nw][ch]) son[nw][ch] = ++ idx;
		nw = son[nw][ch];
	}
	mp[id] = nw;
}

void get_fail()
{
	queue <int> q;
	for(int i = 0; i < 26; i ++){
		int u = son[0][i];
		if(u){
			fail[u] = 0;
			q.push(u);
		}
	}
	while(q.size()){
		int p = q.front(); q.pop();
		int f = fail[p];
		for(int i = 0; i < 26; i ++){
			int u = son[p][i];
			if(u){
				fail[u] = son[f][i];
				idg[fail[u]] ++;
				q.push(u);
			}
			else son[p][i] = son[f][i];
		}
	}
}

void query(string s)
{
	int nw = 0;
	for(int i = 0; i < s.length(); i ++){
		int ch = s[i] - 'a';
		nw = son[nw][ch];
		vis[nw] ++;
	}
}

void topu()
{
	queue <int> q;
	for(int i = 1; i <= idx; i ++){
		if(idg[i] == 0) q.push(i);
	}
	while(q.size()){
		int p = q.front(); q.pop();
		ans[p] += vis[p];
		int f = fail[p];
		vis[f] += vis[p];
		idg[f] --;
		if(idg[f] == 0) q.push(f);
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	
	cin >> n;
	for(int i = 1; i <= n; i ++){
		string s; cin >> s;
		add_trie(s, i);
	}
	get_fail();
	string t; cin >> t;
	query(t);
	topu();
	for(int i = 1; i <= n; i ++)
		cout << ans[mp[i]] << endl;
	
	return 0;
}
/*
  拓扑优化过的 AC 自动机
 */
