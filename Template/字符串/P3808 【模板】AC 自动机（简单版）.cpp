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
int son[maxn][26], edcnt[maxn], fail[maxn], idx;

void add_trie(string s)
{
	int nw = 0;
	for(int i = 0; i < s.length(); i ++){
		int ch = s[i] - 'a';
		if(!son[nw][ch]) son[nw][ch] = ++ idx;
		nw = son[nw][ch];
	}
	edcnt[nw] ++;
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
				q.push(u);
			}
			else son[p][i] = son[f][i];
		}
	}
}
int query(string s)
{
	int sum = 0, nw = 0;
	for(int i = 0; i < s.length(); i ++){
		int ch = s[i] - 'a';
		nw = son[nw][ch];
		for(int tmp = nw; tmp && ~edcnt[tmp]; tmp = fail[tmp]){
			sum += edcnt[tmp];
			edcnt[tmp] = -1;//每个模式串只统计一次
		}
	}
	return sum;
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	
	cin >> n;
	for(int i = 1; i <= n; i ++){
		string s; cin >> s;
		add_trie(s);
	}
	get_fail();
	string t; cin >> t;
	cout << query(t);
	
	return 0;
}
