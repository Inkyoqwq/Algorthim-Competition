#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

int n, m;
int tree[N];

int lowbit(int x) {return x & (-x);}
void add(int x, int k)
{
	for(; x <= n; x += lowbit(x))
		tree[x] += k;
}

int query(int k)
{
	int cur = 0;
	for(int i = 20; i >= 0; i --){
		int x = cur + (1 << i);
		if(x > n) continue;
		if(tree[x] <= k){
			cur = x;
			k -= tree[x];
		}
	}
	return cur;
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i ++){
		int k; cin >> k;
		add(i, k);
	}
	for(int i = 1; i <= m; i ++){
		int op; cin >> op;
		if(op == 1){
			int x, k; cin >> x >> k;
			add(x, k);
		}
		else{
			int k; cin >> k;
			cout << query(k) << endl;
		}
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
  5 3
  2 7 4 3 9
  2 3
  2 13
  2 26
  
  (2 9 13 16 25)
  (2 9 18 21 28)
  (2 13 22 25 32)
 */
