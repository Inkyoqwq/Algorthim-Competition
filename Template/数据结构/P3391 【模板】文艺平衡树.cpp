#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int son[maxn][2], fa[maxn], siz[maxn], val[maxn], cnt[maxn], tag[maxn];
int root, tot;

void push_up(int x)
{
	siz[x] = siz[son[x][0]] + siz[son[x][1]] + cnt[x];
}

void push_down(int x)
{
	if(x && tag[x]){
		if(son[x][0]) tag[son[x][0]] ^= 1;
		if(son[x][1]) tag[son[x][1]] ^= 1;
		swap(son[x][0], son[x][1]);
		tag[x] = 0;
	}
}

bool checkson(int x)
{
	return (son[fa[x]][1] == x);
}

void clean(int x)
{
	son[x][0] = son[x][1] = cnt[x] = siz[x] = fa[x] = val[x] = 0;
}

void rorate(int x)
{
	int f = fa[x], gf = fa[f], chk = checkson(x); //checkson: 0 为左儿子，1 为右儿子
	push_down(f); push_down(x);
	//下注释以右旋为例（即 chk = 0)
	son[f][chk] = son[x][chk ^ 1]; //将 f 的左儿子设为 x 的右儿子
	if(son[x][chk ^ 1]) fa[son[x][chk ^ 1]] = f; //如果 x 右儿子存在，将其 fa 设为 f
	son[x][chk ^ 1] = f; //将 x 右儿子设为 f
	fa[f] = x; //将 f 的 fa 设为 x
	fa[x] = gf; //将 x 的 fa 设为 gf
	if(gf) son[gf][f == son[gf][1]] = x; //如果 gf 存在，将 gf 中 f 原来占的儿子位置设为 x
	push_up(f); push_up(x); //pushup 维护
}

void splay(int x, int goal = 0)
{
	for(int f = fa[x]; (f = fa[x]) != goal; rorate(x)){
		if(fa[f] != goal) rorate(checkson(x) == checkson(f) ? f : x);
	}
	if(!goal) root = x;
}

int build(int l, int r, int f = 0)
{
	if(l > r) return 0;
	int x = ++ tot;
	int mid = (l + r) >> 1;
	fa[x] = f, cnt[x] = 1, val[x] = mid;
	son[x][0] = build(l, mid - 1, x);
	son[x][1] = build(mid + 1, r, x);
	push_up(x);
	return x;
}

int query_num(int k)
{
	int cur = root;
	while(1){
		push_down(cur);
		if(siz[son[cur][0]] >= k){
			cur = son[cur][0];
		}
		else{
			k -= siz[son[cur][0]] + cnt[cur];
			if(k <= 0){
				splay(cur);
				return cur;
			}
			cur = son[cur][1];
		}
	}
}

int _find(int x)
{
	return query_num(x + 1);
	//存的数从 0 开始，找 x 即找排名为 x + 1 的。
}

void rev(int l, int r)
{
	int fl = _find(l - 1);
	int fr = _find(r + 1);
	splay(fl); splay(fr, fl);
	int pos = son[root][1]; pos = son[pos][0];
	tag[pos] ^= 1;
}

void dfs(int x)
{
	push_down(x);
	if(son[x][0]) dfs(son[x][0]);
	if(val[x] && val[x] != n + 1) cout << val[x] << ' ';
	if(son[x][1]) dfs(son[x][1]);
}

void solve()
{
	cin >> n >> m;
	root = build(0, 5);
	for(int i = 1; i <= m; i ++){
		int l, r; cin >> l >> r;
		rev(l, r);
	}
	dfs(root);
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
