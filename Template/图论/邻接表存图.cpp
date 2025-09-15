#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

struct Edge
{
	int to, w;
};
vector <Edge> edges[maxn];

void add_edge(int u, int v, int w)
{
	Edge e = {v, w};
	edges[u].push_back(e);
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	
	int n, m; cin >> n >> m;
	for(int i = 1; i <= m; i ++){
		int u, v, w; cin >> u >> v >> w;
		add_edge(u, v, w);
	}
	for(int i = 1; i <= n; i ++){
		for(auto [to, w] : edges[i]){
			cout << i << "->" << to << ":" << w << endl;
		}
	}
	
	return 0;
}
