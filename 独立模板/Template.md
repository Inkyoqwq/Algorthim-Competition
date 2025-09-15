[TOC]

# 背包

## dfs 序优化树上背包

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 1050
#define maxm 5050 
#define endl '\n'
#define ll long long
using namespace std;

int n, m, root;
int head[maxn], nxt[maxn], to[maxn], cnt;
int v[maxn], w[maxn], fa[maxn], dp[maxn][maxm], siz[maxn];
int tim, link[maxn];

void add_edge(int u, int v)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

void dfs(int x)
{
	siz[x] = 1;
	for(int i = head[x]; i; i = nxt[i])
	{
		int y = to[i];
		dfs(y);
		siz[x] += siz[y];
	}
	link[++ tim] = x;
}

int main()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i ++)
	{
		cin >> v[i] >> w[i] >> fa[i];
		add_edge(fa[i], i);
	}
	dfs(0);
	for(int i = 1; i <= n + 1; i ++)
		for(int j = m; j >= 0; j --)
		{
			int ti = link[i];
			dp[i][j] = dp[i - siz[ti]][j];
			if(j >= v[ti])
				dp[i][j] = max(dp[i][j], dp[i - 1][j - v[ti]] + w[ti]);
		}
	cout << dp[n][m];
	return 0;
}
/*
用 dfs 出栈顺序标记每个点
这样可以保证子树的编号一定更小
编号为 i - size[i] + 1 ~ i 的都是 i 自己或自己的子节点

dp[i][j] = min dp[i - size[i]][j], dp[i - 1][j - v[i]] + w[i] （不选子树，或者选）
*/ 
```



# 排序

## 堆排序

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 100050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

int n;

template <typename T, int maxx> class SmallRootHeap //手搓小根堆 ^^ 
{
	private:
		T heap[maxx];
		int len;
		void maintain(int x)
		{
			int y = x;
			if((x << 1) <= len && heap[y] > heap[x << 1]) y = x << 1;
			if((x << 1 | 1) <= len && heap[y] > heap[x << 1 | 1]) y = x << 1 | 1;
			if(x != y) swap(heap[x], heap[y]), maintain(y);
		}
	public:
		void push(T elem)
		{
			heap[++ len] = elem;
			for(int i = len; i != 1 && heap[i >> 1] > heap[i]; i >>= 1) 
				swap(heap[i >> 1], heap[i]);
		}
		bool empty() {return !len;}
		void pop()
		{
			if(empty()) return;
			swap(heap[1], heap[len]); -- len;
			maintain(1);
		}
		T& top() {return heap[1];}
};

SmallRootHeap <int, maxn> h;

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n;
	for(int i = 1; i <= n; i ++)
	{
		int x; cin >> x;
		h.push(x);
	}
	for(int i = 1; i <= n; i ++) 
	{
		cout << h.top() << ' ';
		h.pop();
	}
	return 0;
}

```



## 基数排序

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

inline void radix_sort(unsigned A[], int len)
{
	unsigned *B = new unsigned[len];
	int r = 65535, L[r + 1] = {0}, H[r + 1] = {0};
	for(int i = 0; i < len; ++ i)
		L[A[i] & r]++, H[(A[i] >> 16) & r]++; // 计数
	for(int i = 1; i <= r; ++ i)
		L[i] += L[i - 1], H[i] += H[i - 1]; // 求前缀和
	for(int i = len - 1; i >= 0; -- i)
		B[-- L[A[i] & r]] = A[i]; // 对低位进行计数排序
	for(int i = len - 1; i >= 0; -- i)
		A[-- H[(B[i] >> 16) & r]] = B[i]; // 对高位进行计数排序
	free(B);
}

void solve()
{
	int n; cin >> n;
	unsigned *A = new unsigned[n];
	for(int i = 0; i < n; i ++) cin >> A[i];
	radix_sort(A, n);
	for(int i = 0; i < n; i ++) cout << A[i] << ' ';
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
```

# 树论

## 树链剖分+线段树

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, mod;
int a[maxn];
ll sum[maxn << 2], tag[maxn << 2];

int ls(int p) {return p << 1;}
int rs(int p) {return p << 1 | 1;}

void push_up(int p)
{
	sum[p] = sum[ls(p)] + sum[rs(p)];
	sum[p] %= mod;
}

void build(int p, int l, int r)
{
	if(l == r) {sum[p] = a[l] % mod; return;}
	int mid = (l + r) >> 1;
	build(ls(p), l, mid);
	build(rs(p), mid + 1, r);
	push_up(p);
}

void f(int p, int l, int r, ll k)
{
	tag[p] += k;
	sum[p] += (r - l + 1) * k;
	tag[p] %= mod, sum[p] %= mod;
}

void push_down(int p, int l, int r)
{
	int mid = (l + r) >> 1;
	f(ls(p), l, mid, tag[p]);
	f(rs(p), mid + 1, r, tag[p]);
	tag[p] = 0;
}

void update(int ul, int ur, int p, int l, int r, ll k)
{
	if(ul <= l && ur >= r){
		f(p, l, r, k);
		return;
	}
	push_down(p, l, r);
	int mid = (l + r) >> 1;
	if(ul <= mid) update(ul, ur, ls(p), l, mid, k);
	if(ur > mid) update(ul, ur, rs(p), mid + 1, r, k);
	push_up(p);
}

ll query(int ql, int qr, int p, int l, int r)
{
	ll res = 0;
	if(ql <= l && qr >= r){
		return sum[p];
	}
	push_down(p, l, r);
	int mid = (l + r) >> 1;
	if(ql <= mid) res += query(ql, qr, ls(p), l, mid);
	if(qr > mid) res += query(ql, qr, rs(p), mid + 1, r);
	return res % mod;
}

//--- sgt ---

int head[maxn], nxt[maxm], to[maxm], cnt;
int dep[maxn], fa[maxn], siz[maxn], hson[maxn], tp[maxn];
int dfn[maxn], rdfn[maxn], tim;

void add_edge(int u, int v)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

void dfs1(int x, int ft, int d)
{
	dep[x] = d, fa[x] = ft, siz[x] = 1;
	int mxs = 0;
	for(int i = head[x]; i; i = nxt[i]){
		int y = to[i];
		if(y == fa[x]) continue;
		dfs1(y, x, d + 1);
		siz[x] += siz[y];
		if(siz[y] > mxs){
			mxs = siz[y], hson[x] = y;
		}
	}
}

void dfs2(int x)
{
	dfn[x] = ++ tim;
	if(hson[x]){
		tp[hson[x]] = tp[x];
		dfs2(hson[x]);
	}
	for(int i = head[x]; i; i = nxt[i]){
		int y = to[i];
		if(y == fa[x]) continue;
		if(!tp[y]){
			tp[y] = y;
			dfs2(y);
		}
	}
	rdfn[x] = tim;
}

void update_path(int a, int b, ll k)
{
	while(tp[a] != tp[b]){
		if(dep[tp[a]] > dep[tp[b]]){
			update(dfn[tp[a]], dfn[a], 1, 1, n, k);
			a = fa[tp[a]];
		}
		else{
			update(dfn[tp[b]], dfn[b], 1, 1, n, k);
			b = fa[tp[b]];
		}
	}
	if(dep[a] > dep[b]) update(dfn[b], dfn[a], 1, 1, n, k);
	else update(dfn[a], dfn[b], 1, 1, n, k);
}

ll query_path(int a, int b)
{
	ll res = 0;
	while(tp[a] != tp[b]){
		if(dep[tp[a]] > dep[tp[b]]){
			res += query(dfn[tp[a]], dfn[a], 1, 1, n);
			a = fa[tp[a]];
		}
		else{
			res += query(dfn[tp[b]], dfn[b], 1, 1, n);
			b = fa[tp[b]];
		}
	}
	if(dep[a] > dep[b]) res += query(dfn[b], dfn[a], 1, 1, n);
	else res += query(dfn[a], dfn[b], 1, 1, n);
	return res % mod;
}

void update_subtree(int x, ll k)
{
	update(dfn[x], rdfn[x], 1, 1, n, k);
}

ll query_subtree(int x)
{
	return query(dfn[x], rdfn[x], 1, 1, n);
}

//--- 树链剖分 ---

int b[maxn];

void solve()
{
	int m, s;
	cin >> n >> m >> s >> mod;
	for(int i = 1; i <= n; i ++) cin >> b[i];
	for(int i = 1; i < n; i ++){
		int u, v; cin >> u >> v;
		add_edge(u, v); add_edge(v, u);
	}
	dfs1(s, -1, 1);
	tp[s] = s;
	dfs2(s);
	for(int i = 1; i <= n; i ++) a[dfn[i]] = b[i];
	build(1, 1, n);
	for(int i = 1; i <= m; i ++){
		int op; cin >> op;
		if(op == 1){
			int x, y; ll z; cin >> x >> y >> z;
			update_path(x, y, z);
		}
		else if(op == 2){
			int x, y; cin >> x >> y;
			cout << query_path(x, y) << endl;
		}
		else if(op == 3){
			int x; ll z; cin >> x >> z;
			update_subtree(x, z);
		}
		else if(op == 4){
			int x; cin >> x;
			cout << query_subtree(x) << endl;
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
```

## 点分治

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 1e7 + 5;

int n, m;
vector <pair <int, int> > G[N];
int q[105];
int curn, ctr = -1, siz[N];
bool del[N];

void dfs(int p, int fa)
{
	int mss = 0;
	siz[p] = 1;
	for(auto [s, val] : G[p]){
		if(s == fa || del[s]) continue;
		dfs(s, p);
		if(~ctr) return;
		siz[p] += siz[s];
		mss = max(mss, siz[s]);
	}
	mss = max(curn - siz[p], mss);
	if(mss <= curn / 2){
		ctr = p;
		siz[fa] = curn - siz[p];
	}
}

int tmpl[M], ans[N];
vector <int> rc;
void dfs2(int p, int fa, int len)
{
	for(int i = 1; i <= m; i ++){
		if(len > q[i]) continue;
		ans[i] += tmpl[q[i] - len] + (len == q[i]);
	}
	if(len <= 1e7) rc.push_back(len);
	for(auto [s, val] : G[p]){
		if(s == fa || del[s]) continue;
		dfs2(s, p, len + val);
	}
}

set <int> st;
void run(int p)
{
	for(auto [s, val] : G[p]){
		if(del[s]) continue;
		dfs2(s, p, val);
		for(int e : rc){
			tmpl[e] ++;
			st.insert(e);
		}
		rc.clear();
	}
	for(int e : st) tmpl[e] = 0;
	st.clear();
	del[p] = true;
	for(auto [s, val] : G[p]){
		if(del[s]) continue;
		curn = siz[s];
		ctr = -1;
		dfs(s, 0);
		run(ctr);
	}
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i < n; i ++){
		int u, v, w; cin >> u >> v >> w;
		G[u].push_back({v, w}); G[v].push_back({u, w});
	}
	for(int i = 1; i <= m; i ++){
		cin >> q[i];
	}
	curn = n; ctr = -1;
	dfs(1, 0);
	run(ctr);
	for(int i = 1; i <= m; i ++){
		if(!ans[i]) cout << "NAY" << endl;
		else cout << "AYE" << endl;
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
//询问距离为 k 的点对
```

## 笛卡尔树

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 10000050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

int n, a[maxn];
int stk[maxn], top;
int ls[maxn], rs[maxn];

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n;
	for(int i = 1; i <= n; i ++) cin >> a[i];
	for(int i = 1; i <= n; i ++)
	{
		while(top && a[stk[top]] > a[i])
			ls[i] = stk[top --];
		if(top) rs[stk[top]] = i;
		stk[++ top] = i;
	}
	ll lxor = 0, rxor = 0;
	for(int i = 1; i <= n; i ++)
	{
		lxor ^= 1ll * i * (ls[i] + 1);
		rxor ^= 1ll * i * (rs[i] + 1);
	}
	cout << lxor << ' ' << rxor;
	return 0;
}
/*
  笛卡尔树的性质：下标满足二叉搜索树，权值满足堆
 */
```

# 数据结构

## Splay

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int son[maxn][2], fa[maxn], siz[maxn], val[maxn], cnt[maxn];
int root, tot;

void push_up(int x)
{
	siz[x] = siz[son[x][0]] + siz[son[x][1]] + cnt[x];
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
	//下注释以右旋为例（即 chk = 0)
	son[f][chk] = son[x][chk ^ 1]; //将 f 的左儿子设为 x 的右儿子
	if(son[x][chk ^ 1]) fa[son[x][chk ^ 1]] = f; //如果 x 右儿子存在，将其 fa 设为 f
	son[x][chk ^ 1] = f; //将 x 右儿子设为 f
	fa[f] = x; //将 f 的 fa 设为 x
	fa[x] = gf; //将 x 的 fa 设为 gf
	if(gf) son[gf][f == son[gf][1]] = x; //如果 gf 存在，将 gf 中 f 原来占的儿子位置设为 x
	push_up(f); push_up(x); //pushup 维护
}

void splay(int x)
{
	for(int f = fa[x]; (f = fa[x]) != 0; rorate(x)){
		if(fa[f]) rorate(checkson(x) == checkson(f) ? f : x);
	}
	root = x;
}

void ins(int k)
{ 
	if(!root){
		root = ++ tot;
		val[tot] = k, siz[tot] = cnt[tot] = 1;
		return;
	}
	int f = 0, cur = root;
	while(1){
		if(val[cur] == k){
			cnt[cur] ++;
			push_up(cur), push_up(f);
			splay(cur);
			break;
		}
		f = cur, cur = son[cur][val[cur] < k];
		if(!cur){
			val[++ tot] = k;
			siz[tot] = cnt[tot] = 1;
			fa[tot] = f, son[f][val[f] < k] = tot;
			push_up(f);
			splay(tot);
			break;
		}
	}
}

int query_rank(int k)
{
	int res = 0, cur = root;
	while(1){
		if(!cur) return res + 1;
		if(val[cur] > k){
			cur = son[cur][0];
		}
		else{
			res += siz[son[cur][0]];
			if(val[cur] == k){
				splay(cur);
				return res + 1;
			}
			res += cnt[cur];
			cur = son[cur][1];
		}
	}
}

int query_num(int k)
{
	int cur = root;
	while(1){
		if(siz[son[cur][0]] >= k){
			cur = son[cur][0];
		}
		else{
			k -= siz[son[cur][0]] + cnt[cur];
			if(k <= 0){
				splay(cur);
				return val[cur];
			}
			cur = son[cur][1];
		}
	}
}

int pre()
{
	int cur = son[root][0];
	while(son[cur][1]) cur = son[cur][1];
	return cur;
}

int suf()
{
	int cur = son[root][1];
	while(son[cur][0]) cur = son[cur][0];
	return cur;
}

void del(int k)
{
	int qwq = query_rank(k); //调用一次 queryrank，将要删的数旋至根结点
	if(cnt[root] > 1){
		cnt[root] --, siz[root] --;
		return;
	}
	if(!son[root][0] && !son[root][1]){
		clean(root);
		root = 0;
		return;
	}
	if(!son[root][0]){
		int cur = root;
		root = son[root][1];
		fa[root] = 0;
		clean(cur);
		return;
	}
	if(!son[root][1]){
		int cur = root;
		root = son[root][0];
		fa[root] = 0;
		clean(cur);
		return;
	}
	int cur = root; 
	int newroot = pre(); //如果要删的数左右儿子都存在，那么将其的前驱作为新根
	splay(newroot);
	fa[son[cur][1]] = root;
	son[root][1] = son[cur][1];
	clean(cur);
	push_up(root);
}

int query_pre(int k)
{
	ins(k);
	int res = pre();
	del(k);
	return val[res];
}

int query_suf(int k)
{
	ins(k);
	int res = suf();
	del(k);
	return val[res];
}

void solve()
{
	int n; cin >> n;
	for(int i = 1; i <= n; i ++){
		int op, k; cin >> op >> k;
		switch (op){
		case 1:
			ins(k);
			break;
		case 2:
			del(k);
			break;
		case 3:
			cout << query_rank(k) << endl;
			break;
		case 4:
			cout << query_num(k) << endl;
			break;
		case 5:
			cout << query_pre(k) << endl;
			break;
		case 6:
			cout << query_suf(k) << endl;
			break;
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
```

## Treap

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 100050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

struct Treap
{
	int val, ord, ls, rs, siz, cnt;
} tree[maxn]; int tot;
#define val(x) tree[x].val
#define ord(x) tree[x].ord
#define ls(x) tree[x].ls
#define rs(x) tree[x].rs
#define siz(x) tree[x].siz
#define cnt(x) tree[x].cnt

void push_up(int x)
{
	siz(x) = siz(ls(x)) + siz(rs(x)) + cnt(x);
}

void rrotate(int &p) //右旋
{
	int tmp = ls(p);
	ls(p) = rs(tmp), rs(tmp) = p;
	siz(tmp) = siz(p);
	push_up(p);
	p = tmp;
}

void lrotate(int &p) //左旋
{
	int tmp = rs(p);
	rs(p) = ls(tmp), ls(tmp) = p;
	siz(tmp) = siz(p);
	push_up(p);
	p = tmp;
}

void _add(int &p, int k)
{
	if(!p){
		p = ++ tot;
		siz(p) = cnt(p) = 1, val(p) = k;
		ord(p) = rand();
		return;
	}
	siz(p) ++;
	if(val(p) == k) cnt(p) ++;
	else if(val(p) > k){
		_add(ls(p), k);
		if(ord(p) > ord(ls(p))) rrotate(p);
	}
	else{
		_add(rs(p), k);
		if(ord(p) > ord(rs(p))) lrotate(p);
	}
}

void _del(int &p, int k)
{
	if(!p) return;
	if(val(p) == k){
		if(cnt(p) > 1){
			cnt(p) --, siz(p) --;
			return;
		}
		if(!ls(p) || !rs(p)){
			p = ls(p) + rs(p);
			return;
		}
		else if(ord(ls(p)) < ord(rs(p))){
			rrotate(p);
			_del(p, k);
		}
		else{
			lrotate(p);
			_del(p, k);
		}
	}
	else{
		if(val(p) < k){
			_del(rs(p), k);
			siz(p) --;
		}
		else{
			_del(ls(p), k);
			siz(p) --;
		}
	}
}

int query_rank(int p, int k) //查询 k 的排名
{
	if(!p) return 1;
	if(k < val(p)) return query_rank(ls(p), k);
	else if(k > val(p)) return siz(ls(p)) + cnt(p) + query_rank(rs(p), k);
	else return siz(ls(p)) + 1;
}

int query_num(int p, int k) //查询排名为 k 的数
{
	if(!p) return 0;
	if(k <= siz(ls(p))) return query_num(ls(p), k);
	else if(k > siz(ls(p)) + cnt(p)) return query_num(rs(p), k - siz(ls(p)) - cnt(p));
	else return val(p);
}

int query_pre(int p, int k)
{
	int res = -1;
	while(p){
		if(val(p) < k) res = val(p), p = rs(p);
		else p = ls(p);
	}
	return res;
}

int query_suf(int p, int k)
{
	int res = -1;
	while(p){
		if(val(p) > k) res = val(p), p = ls(p);
		else p = rs(p);
	}
	return res;
}

void solve()
{
	int n; cin >> n;
	int root = 0;
	for(int i = 1; i <= n; i ++){
		int op, k; cin >> op >> k;
		switch (op){
		case 1:
			_add(root, k);
			break;
		case 2:
			_del(root, k);
			break;
		case 3:
			cout << query_rank(root, k) << endl;
			break;
		case 4:
			cout << query_num(root, k) << endl;
			break;
		case 5:
			cout << query_pre(root, k) << endl;
			break;
		case 6:
			cout << query_suf(root, k) << endl;
			break;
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
```

## fhpTreap

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

struct Node{
	int ls, rs, val, siz, cnt;
	unsigned int pri = rng();
} tree[N]; int tot = 0, root;
#define val(x) tree[x].val
#define pri(x) tree[x].pri
#define ls(x) tree[x].ls
#define rs(x) tree[x].rs
#define siz(x) tree[x].siz
#define cnt(x) tree[x].cnt

int addnode(int k)
{
	++ tot;
	ls(tot) = rs(tot) = 0;
	val(tot) = k;
	pri(tot) = rng();
	siz(tot) = cnt(tot) = 1;
	return tot;
}

void dfs(int p)
{
	cout << p << ":" << val(p) << ' ' << siz(p) << endl;
	if(ls(p)) cout << p << " ls->" << ls(p) << endl, dfs(ls(p));
	if(rs(p)) cout << p << " rs->" << rs(p) << endl, dfs(rs(p));
}

void pushup(int p)
{
	siz(p) = siz(ls(p)) + siz(rs(p)) + cnt(p);
}

void split(int p, int k, int &rt1, int &rt2)
{
	if(!p){
		rt1 = rt2 = 0; return;
	}
	if(k < val(p)){
		rt2 = p;
		split(ls(p), k, rt1, ls(p));
	}
	else{
		rt1 = p;
		split(rs(p), k, rs(p), rt2);
	}
	pushup(p);
}

int merge(int rt1, int rt2)
{
	if(!rt1 || !rt2) return rt1 | rt2;
	if(pri(rt1) < pri(rt2)){
		rs(rt1) = merge(rs(rt1), rt2);
		pushup(rt1);
		return rt1;
	}
	else{
		ls(rt2) = merge(rt1, ls(rt2));
		pushup(rt2);
		return rt2;
	}
}

int kth(int p, int k)
{
	if(!p) return 0;
	if(k <= siz(ls(p))) return kth(ls(p), k);
	else if(k > siz(ls(p)) + cnt(p)) return kth(rs(p), k - siz(ls(p)) - cnt(p));
	else return val(p);
}

int rk(int p, int k)
{
	if(!p) return 1;
	if(k < val(p)) return rk(ls(p), k);
	else if(k > val(p)) return siz(ls(p)) + cnt(p) + rk(rs(p), k);
	else return siz(ls(p)) + 1;
}

void ins(int k)
{
	int rt1, rt2, rt3;
	split(root, k, rt1, rt3);
	split(rt1, k - 1, rt1, rt2);
	if(rt2) cnt(rt2) ++, siz(rt2) ++;
	else rt2 = addnode(k);
	root = merge(merge(rt1, rt2), rt3);
}

void del(int k)
{
	int rt1, rt2, rt3;
	split(root, k, rt1, rt3);
	split(rt1, k - 1, rt1, rt2);
	cnt(rt2) --, siz(rt2) --;
	if(cnt(rt2)) root = merge(merge(rt1, rt2), rt3);
	else root = merge(rt1, rt3);
}

int pre(int k)
{
	return kth(root, rk(root, k) - 1);
}

int suf(int k)
{
	return kth(root, rk(root, k + 1));
}

void solve()
{
	int n; cin >> n;
	root = 0;
	for(int i = 1; i <= n; i ++){
		int op, k; cin >> op >> k;
		switch (op){
		case 1:
			ins(k);
			break;
		case 2:
			del(k);
			break;
		case 3:
			cout << rk(root, k) << endl;
			break;
		case 4:
			cout << kth(root, k) << endl;
			break;
		case 5:
			cout << pre(k) << endl;
			break;
		case 6:
			cout << suf(k) << endl;
			break;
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
```

## 文艺平衡树

```cpp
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
```

## 带修莫队

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 150050
#define maxm 1000050 
#define maxq 150050
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int sq;
struct Query
{
	int l, r, t, id;
	bool operator < (const Query &A){
		if(l / sq != A.l / sq) return l < A.l;
		if(r / sq != A.r / sq) return r < A.r;
		return t < A.t;
	}
} q[maxq];

struct fix
{
	int p, x;
} f[maxq];

int cntq, cntf;
int a[maxn], cnt[maxm], cur, ans[maxq];

void _add(int p)
{
	if(cnt[p] == 0) cur ++;
	cnt[p] ++;
}

void _del(int p)
{
	cnt[p] --;
	if(cnt[p] == 0) cur --;
}

void solve()
{
	int n, m; cin >> n >> m;
	sq = pow(n, 2.0 / 3.0);
	for(int i = 1; i <= n; i ++) cin >> a[i];
	for(int i = 1; i <= m; i ++){
		char op; cin >> op;
		if(op == 'Q'){
			cin >> q[++ cntq].l >> q[cntq].r;
			q[cntq].id = cntq, q[cntq].t = cntf;
		}
		else{
			cin >> f[++ cntf].p >> f[cntf].x;
		}
	}
	sort(q + 1, q + cntq + 1);
	int l = 1, r = 0, lst = 0;
	for(int i = 1; i <= cntq; i ++){
		while(l > q[i].l) _add(a[-- l]);
		while(r < q[i].r) _add(a[++ r]);
		while(l < q[i].l) _del(a[l ++]);
		while(r > q[i].r) _del(a[r --]);
		while(lst < q[i].t){
			++ lst;
			if(f[lst].p >= l && f[lst].p <= r){
				_add(f[lst].x);
				_del(a[f[lst].p]);
			}
			swap(f[lst].x, a[f[lst].p]);
		}
		while(lst > q[i].t){
			if(f[lst].p >= l && f[lst].p <= r){
				_add(f[lst].x);
				_del(a[f[lst].p]);
			}
			swap(f[lst].x, a[f[lst].p]);
			-- lst;
		}
		ans[q[i].id] = cur;
	}
	for(int i = 1; i <= cntq; i ++){
		cout << ans[i] << endl;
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
```

## 分块

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 100050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
ll a[maxn];
int st[405], ed[405], siz[405], bel[maxn];
ll sum[405], tag[405];

void init()
{
	int sq = sqrt(n);
	for(int i = 1; i <= sq; i ++){
		st[i] = ed[i - 1] + 1;
		ed[i] = st[i] + sq - 1;
	}
	ed[sq] = n;
	for(int i = 1; i <= sq; i ++){
		for(int j = st[i]; j <= ed[i]; j ++){
			bel[j] = i;
			sum[i] += a[j];
		}
		siz[i] = ed[i] - st[i] + 1;
	}
}

void update(int l, int r, int k)
{
	if(bel[l] == bel[r]){
		for(int i = l; i <= r; i ++){
			a[i] += k;
			sum[bel[i]] += k;
		}
	}
	else{
		for(int i = l; i <= ed[bel[l]]; i ++){
			a[i] += k;
			sum[bel[i]] += k;
		}
		for(int i = st[bel[r]]; i <= r; i ++){
			a[i] += k;
			sum[bel[i]] += k;
		}
		for(int i = bel[l] + 1; i < bel[r]; i ++){
			tag[i] += k;
		}
	}
}

ll query(int l, int r)
{
	ll res = 0;
	if(bel[l] == bel[r]){
		for(int i = l; i <= r; i ++){
			res += a[i] + tag[bel[i]];
		}
	}
	else{
		for(int i = l; i <= ed[bel[l]]; i ++){
			res += a[i] + tag[bel[i]];
		}
		for(int i = st[bel[r]]; i <= r; i ++){
			res += a[i] + tag[bel[i]];
		}
		for(int i = bel[l] + 1; i < bel[r]; i ++){
			res += sum[i] + tag[i] * siz[i];
		}
	}
	return res;
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> a[i];
	init();
	for(int i = 1; i <= m; i ++){
		int op; cin >> op;
		if(op == 1){
			int l, r, k; cin >> l >> r >> k;
			update(l, r, k);
		}
		else{
			int l, r; cin >> l >> r;
			cout << query(l, r) << endl;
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
```

## 可持久化 Trie

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 6e5 + 5, M = 2e5 + 5;

int n, m;
int root[N], ch[N * 33][2], val[N * 33], cnt;
int a[N], sum[N];

void ins(int p, int q, int k)
{
	for(int i = 28; i >= 0; i --){
		ch[p][0] = ch[q][0], ch[p][1] = ch[q][1];
		int u = (k >> i) & 1;
		ch[p][u] = ++ cnt;
		p = ch[p][u], q = ch[q][u];
		val[p] = val[q] + 1;
	}
}

int query(int p, int q, int k)
{
	int ret = 0;
	for(int i = 28; i >= 0; i --){
		int u = (k >> i) & 1;
		if(val[ch[p][!u]] - val[ch[q][!u]]) ret |= (1 << i), p = ch[p][!u], q = ch[q][!u];
		else p = ch[p][u], q = ch[q][u];
	}
	return ret;
}

void solve()
{
	cin >> n >> m;
	
	for(int i = 1; i <= n; i ++) cin >> a[i];
	for(int i = 1; i <= n; i ++){
		sum[i] = sum[i - 1] ^ a[i];
		root[i] = ++ cnt;
		ins(root[i], root[i - 1], sum[i]);
	}
	
	for(int i = 1; i <= m; i ++){
		char op; cin >> op;
		if(op == 'A'){
			int x; cin >> x;
			++ n;
			sum[n] = sum[n - 1] ^ x;
			root[n] = ++ cnt;
			ins(root[n], root[n - 1], sum[n]);
		}
		else{
			int l, r, x; cin >> l >> r >> x;
			int k = x ^ sum[n]; -- l, -- r;
			if(l == 0) cout << max(k, query(root[r], root[l], k)) << endl;
			else cout << query(root[r], root[l - 1], k) << endl;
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
```

## 树套树（树状数组套主席树）

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 100050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int a[maxn], fmp[maxn * 2];
unordered_map <int, int> mp; int cnt = 0;

struct sgt
{
	int sum;
	int ls, rs;
} tree[maxn * 400]; int tot = 0;
#define sum(x) tree[x].sum
#define ls(x) tree[x].ls
#define rs(x) tree[x].rs

struct ques
{
	char op;
	int x, y, l, r, k;
} q[maxn];

int roots[maxn];

int lowbit(int x)
{
	return x & (-x);
}

void update_one(int &p, int x, int k, int l = 1, int r = n + m)
{
	if(!p) p = ++ tot;
	sum(p) += k;
	if(l == x && r == x) return;
	int mid = (l + r) >> 1;
	if(x <= mid) update_one(ls(p), x, k, l, mid);
	else update_one(rs(p), x, k, mid + 1, r);
}

void update(int x, int y, bool op)
{
	if(op) //false 代表是添加，true 代表修改
		for(int i = x; i <= n; i += lowbit(i))
			update_one(roots[i], mp[a[x]], -1);
	for(int i = x; i <= n; i += lowbit(i))
		update_one(roots[i], mp[y], 1);
}

int query(int x, vi ta, vi tb, int l = 1, int r = n + m)
{
	if(l == r) return fmp[l];
	int res = 0;
	for(int e : ta) res += sum(ls(e));
	for(int e : tb) res -= sum(ls(e));
	int mid = (l + r) >> 1;
	if(res >= x){
		for(int &e : ta) e = ls(e);
		for(int &e : tb) e = ls(e);
		return query(x, ta, tb, l, mid);
	}
	else{
		for(int &e : ta) e = rs(e);
		for(int &e : tb) e = rs(e);
		return query(x - res, ta, tb, mid + 1, r);
	}
}

int get_num(int l, int r, int k)
{
	vi ta, tb;
	for(int i = l - 1; i; i -= lowbit(i)) tb.emplace_back(roots[i]);
	for(int i = r; i; i -= lowbit(i)) ta.emplace_back(roots[i]);
	return query(k, ta, tb);
}

void solve()
{
	cin >> n >> m;
	vi c;
	for(int i = 1; i <= n; i ++){
		cin >> a[i];
		c.emplace_back(a[i]);
	}
	for(int i = 1; i <= m; i ++){
		char ch; cin >> ch;
		q[i].op = ch;
		if(ch == 'Q'){
			cin >> q[i].l >> q[i].r >> q[i].k;
		}
		else{
			cin >> q[i].x >> q[i].y;
			c.emplace_back(q[i].y);
		}
	}
	sort(c.begin(), c.end());
	for(int e : c)
		if(!mp[e]) mp[e] = ++ cnt, fmp[cnt] = e;
	for(int i = 1; i <= n; i ++){
		update(i, a[i], false);
	}
	for(int i = 1; i <= m; i ++){
		if(q[i].op == 'Q'){
			cout << get_num(q[i].l, q[i].r, q[i].k) << endl;
		}
		else{
			update(q[i].x, q[i].y, true);
			a[q[i].x] = q[i].y;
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
```

## 主席树

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 200050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, m;

int a[maxn], c[maxn];
unordered_map <int, int> mp; int cnt;
int fmp[maxn];

int roots[maxn];

struct Node
{
	int sum;
	int ls, rs;
} tree[maxn << 6]; int tot;
#define sum(p) tree[p].sum
#define ls(p) tree[p].ls
#define rs(p) tree[p].rs

void push_up(int p)
{
	sum(p) = sum(ls(p)) + sum(rs(p));
}

void build(int p = 1, int l = 1, int r = n)
{
	sum(p) = 0;
	if(l == r) return;
	int mid = (l + r) >> 1;
	ls(p) = ++ tot, rs(p) = ++ tot;
	build(ls(p), l, mid);
	build(rs(p), mid + 1, r);
}

void update(int x, int p, int q, int k, int l = 1, int r = n)
{
	if(l == x && r == x){
		sum(q) = sum(p) + k;
		return;
	}
	int mid = (l + r) >> 1;
	ls(q) = ls(p), rs(q) = rs(p);
	if(x <= mid){
		ls(q) = ++ tot;
		update(x, ls(p), ls(q), k, l, mid);
	}
	else{
		rs(q) = ++ tot;
		update(x, rs(p), rs(q), k, mid + 1, r);
	}
	push_up(q);
}

int query(int x, int p, int q, int l = 1, int r = n)
{
	if(l == r){
		return fmp[l];
	}
	int mid = (l + r) >> 1;
	if(sum(ls(q)) - sum(ls(p)) >= x) return query(x, ls(p), ls(q), l, mid);
	else return query(x - (sum(ls(q)) - sum(ls(p))), rs(p), rs(q), mid + 1, r);
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> a[i];
	memcpy(c, a, sizeof(a));
	sort(c + 1, c + 1 + n);
	for(int i = 1; i <= n; i ++){
		if(!mp[c[i]]) mp[c[i]] = ++ cnt;
		fmp[cnt] = c[i];
	}
	roots[0] = 1; ++ tot;
	build();
	for(int i = 1; i <= n; i ++){
		roots[i] = ++ tot;
		update(mp[a[i]], roots[i - 1], roots[i], 1);
	}
	
	for(int i = 1; i <= m; i ++){
		int l, r, k; cin >> l >> r >> k;
		cout << query(k, roots[l - 1], roots[r]) << endl;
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
```

## 区修区查主席树

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

struct Node
{
	ll sum, tag;
	int ls, rs;
} tree[maxn << 6]; int tot;
#define sum(x) tree[x].sum
#define tag(x) tree[x].tag
#define ls(x) tree[x].ls
#define rs(x) tree[x].rs

int n, m;
int a[maxn], roots[maxn];

void build(int p = 1, int l = 1, int r = n)
{
	sum(p) = tag(p) = 0;
	if(l == r){
		sum(p) = a[l];
		return;
	}
	int mid = (l + r) >> 1;
	ls(p) = ++ tot, rs(p) = ++ tot;
	build(ls(p), l, mid);
	build(rs(p), mid + 1, r);
	sum(p) = sum(ls(p)) + sum(rs(p));
}

void update(int ul, int ur, ll k, int p, int q, int l = 1, int r = n)
{
	ls(q) = ls(p), rs(q) = rs(p), tag(q) = tag(p);
	sum(q) = sum(p) + (min(ur, r) - max(ul, l) + 1) * k;
	if(ul <= l && ur >= r){
		tag(q) += k;
		return;
	}
	int mid = (l + r) >> 1;
	if(ul <= mid){
		ls(q) = ++ tot;
		update(ul, ur, k, ls(p), ls(q), l, mid);
	}
	if(ur > mid){
		rs(q) = ++ tot;
		update(ul, ur, k, rs(p), rs(q), mid + 1, r);
	}
}

ll query(int ql, int qr, int p, int l = 1, int r = n, ll tg = 0)
{
	ll res = 0;
	if(ql <= l && qr >= r){
		return sum(p) + (r - l + 1) * tg;
	}
	int mid = (l + r) >> 1;
	if(ql <= mid) res += query(ql, qr, ls(p), l, mid, tg + tag(p));
	if(qr > mid) res += query(ql, qr, rs(p), mid + 1, r, tg + tag(p));
	return res;
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> a[i];
	roots[0] = ++ tot;
	build();
	for(int i = 1; i <= m; i ++){
		int op; cin >> op;
		if(op == 1){
			int l, r; ll k; cin >> l >> r >> k;
			roots[i] = ++ tot;
			update(l, r, k, roots[i - 1], roots[i]);
		}
		else{
			int l, r; cin >> l >> r;
			roots[i] = roots[i - 1];
			cout << query(l, r, roots[i]) << endl;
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
  标记永久化实现
 */
```

## 李超线段树

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 4e4 + 5;
const double eps = 1e-9;
const int mod1 = 39989, mod2 = 1e9;

int cmp(double x, double y){
	if(x - y > eps) return 1;
	if(y - x > eps) return -1;
	return 0;
}

struct Line{
	double k, b;
} line[N]; int cnt = 0;

void add(int xa, int ya, int xb, int yb)
{
	++ cnt;
	if(xa == xb){
		line[cnt].k = 0;
		line[cnt].b = max(ya, yb);
	}
	else{
		line[cnt].k = 1.0 * (ya - yb) / (xa - xb);
		line[cnt].b = ya - line[cnt].k * xa;
	}
}

double calc(int id, int x)
{
	return line[id].k * x + line[id].b;
}

int tag[M << 2];

void push(int p, int l, int r, int u)
{
	int &v = tag[p], mid = l + r >> 1;
	int bmid = cmp(calc(u, mid), calc(v, mid));
	if(bmid == 1 || (bmid == 0 && v > u)) swap(u, v);
	int bl = cmp(calc(u, l), calc(v, l)), br = cmp(calc(u, r), calc(v, r));
	if(bl == 1 || (bl == 0 && v > u)) push(p << 1, l, mid, u);
	if(br == 1 || (br == 0 && v > u)) push(p << 1 | 1, mid + 1, r, u);
}

void update(int u, int ul, int ur, int p = 1, int l = 1, int r = mod1)
{
	if(ul <= l && ur >= r){
		push(p, l, r, u);
		return;
	}
	int mid = l + r >> 1;
	if(ul <= mid) update(u, ul, ur, p << 1, l, mid);
	if(ur > mid) update(u, ul, ur, p << 1 | 1, mid + 1, r);
}

using pdi = pair <double, int>;
pdi pmax(pdi A, pdi B)
{
	if(cmp(A.first, B.first) == 1) return A;
	if(cmp(A.first, B.first) == -1) return B;
	return A.second < B.second ? A : B;
}

pdi query(int x, int p = 1, int l = 1, int r = mod1)
{
	if(r < x || l > x) return {0, 0};
	int mid = l + r >> 1;
	double ret = calc(tag[p], x);
	if(l == r) return {ret, tag[p]};
	return pmax({ret, tag[p]}, pmax(query(x, p << 1, l, mid), query(x, p << 1 | 1, mid + 1, r)));
}

void solve()
{
	int n; cin >> n;
	int lastans = 0;
	for(int i = 1; i <= n; i ++){
		int op; cin >> op;
		if(op == 0){
			int k; cin >> k;
			k = (k + lastans - 1 + mod1) % mod1 + 1;
			cout << (lastans = query(k).second) << endl;
		}
		else{
			int xa, ya, xb, yb; cin >> xa >> ya >> xb >> yb;
			xa = (xa + lastans - 1 + mod1) % mod1 + 1, ya = (ya + lastans - 1 + mod2) % mod2 + 1;
			xb = (xb + lastans - 1 + mod1) % mod1 + 1, yb = (yb + lastans - 1 + mod2) % mod2 + 1;
			if(xa > xb) swap(xa, xb), swap(ya, yb);
			add(xa, ya, xb, yb);
			update(cnt, xa, xb);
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
  1. 在平面上加入一条线段。记第 i 条被插入的线段的标号为 i。
  2. 给定一个数 k，询问与直线 x=k 相交的线段中，交点纵坐标最大的线段的编号。
 */
```

## 二维树状数组

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 2500

using namespace std;

int n, m, q;
int t1[maxn][maxn], t2[maxn][maxn], t3[maxn][maxn], t4[maxn][maxn];

int lowbit(int x)
{
	return x & -x;
}

void add(int x, int y, int k)
{
	for(int i = x; i <= n; i += lowbit(i))
		for(int j = y; j <= m; j += lowbit(j))
	{
		t1[i][j] += k;
		t2[i][j] += k * x;
		t3[i][j] += k * y;
		t4[i][j] += k * x * y;
	}
}
void range_add(int xa, int ya, int xb, int yb, int k)
{
	add(xa, ya, k);
	add(xa, yb + 1, -k);
	add(xb + 1, ya, -k);
	add(xb + 1, yb + 1, k);
}
int query(int x, int y)
{
	int res = 0;
	for(int i = x; i; i -= lowbit(i))
		for(int j = y; j; j -= lowbit(j))
			res += (x + 1) * (y + 1) * t1[i][j]
			- (y + 1) * t2[i][j]
			- (x + 1) * t3[i][j]
			+ t4[i][j];
	return res;
}
int range_ask(int xa, int ya, int xb, int yb)
{
	return query(xb, yb) - query(xb, ya - 1) - query(xa - 1, yb) + query(xa - 1, ya - 1);
}
int main()
{
	char c;
	scanf("%c%d%d", &c, &n, &m);
	while(cin >> c)
	{
		int xa, ya, xb, yb, k;
		scanf("%d%d%d%d", &xa, &ya, &xb, &yb);
		if(c == 'L')
		{
			scanf("%d", &k);
			range_add(xa, ya, xb, yb, k);
		}
		else
			printf("%d\n", range_ask(xa, ya, xb, yb));
	}
	return 0;
}
```



##  区间最值操作

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

/*
  SegmentTreeBeats（吉司机线段树）
  支持以下六种操作：
  - 给一个区间 [l,r] 加上一个整数 x；
  - 把一个区间 [l,r] 内小于 x 的数都变成 x；
  - 把一个区间 [l,r] 内大于 x 的数都变成 x；
  - 求区间 [l,r] 的和；
  - 求区间 [l,r] 的最大值；
  - 求区间 [l,r] 的最小值。
  复杂度 O(q(logn)^2)，实际上接近 O(qlogn)。
 */

class SegmentTreeBeats {
private:
	struct Node {
		Node () {init();}
		Node (ll x): mx(x), mx2(-llinf), cmx(1), mn(x), mn2(llinf), cmn(1), sum(x) {}
		ll mx, mx2, cmx, mn, mn2, cmn, sum;
		void init(){
			mx = mx2 = -llinf, mn = mn2 = llinf;
			cmx = cmn = sum = 0;
		}
	};
	struct Tag {
		Tag () {init();}
		ll mx, mn, ad;
		void init(){
			mx = -llinf, mn = llinf, ad = 0;
		}
	};
	
	int n;
	vector <Node> tr;
	vector <Tag> tag;
	
	friend Node operator + (const Node A, const Node B){
		Node p;
		p.sum = A.sum + B.sum;
		if(A.mx == B.mx){
			p.mx = A.mx, p.cmx = A.cmx + B.cmx;
			p.mx2 = max(A.mx2, B.mx2);
		}
		else if(A.mx > B.mx){
			p.mx = A.mx, p.cmx = A.cmx;
			p.mx2 = max(A.mx2, B.mx);
		}
		else{
			p.mx = B.mx, p.cmx = B.cmx;
			p.mx2 = max(A.mx, B.mx2);
		}
		if(A.mn == B.mn){
			p.mn = A.mn, p.cmn = A.cmn + B.cmn;
			p.mn2 = min(A.mn2, B.mn2);
		}
		else if(A.mn < B.mn){
			p.mn = A.mn, p.cmn = A.cmn;
			p.mn2 = min(A.mn2, B.mn);
		}
		else{
			p.mn = B.mn, p.cmn = B.cmn;
			p.mn2 = min(A.mn, B.mn2);
		}
		return p;
	}
	int ls(int p) {return p << 1;}
	int rs(int p) {return p << 1 | 1;}
	void pull(int p){
		tr[p] = tr[ls(p)] + tr[rs(p)];
	}
	void pushAdd(int p, int l, int r, ll x){
		tr[p].sum += (r - l + 1ll) * x;
		tr[p].mx += x, tr[p].mn += x;
		if(tr[p].mx2 != -llinf) tr[p].mx2 += x;
		if(tr[p].mn2 != llinf) tr[p].mn2 += x;
		if(tag[p].mx != -llinf) tag[p].mx += x;
		if(tag[p].mn != llinf) tag[p].mn += x;
		tag[p].ad += x;
	}
	void pushMin(int p, ll x){
		if(tr[p].mx <= x) return;
		tr[p].sum += (x - tr[p].mx) * tr[p].cmx;
		if(tr[p].mn2 == tr[p].mx) tr[p].mn2 = x;		
		if(tr[p].mn == tr[p].mx) tr[p].mn = x;		
		if(tag[p].mx > x) tag[p].mx = x;
		tr[p].mx = x, tag[p].mn = x;
	}
	void pushMax(int p, ll x){
		if(tr[p].mn >= x) return;
		tr[p].sum += (x - tr[p].mn) * tr[p].cmn;
		if(tr[p].mx2 == tr[p].mn) tr[p].mx2 = x;		
		if(tr[p].mx == tr[p].mn) tr[p].mx = x;		
		if(tag[p].mn < x) tag[p].mn = x;
		tr[p].mn = x, tag[p].mx = x;
	}
	void pushDown(int p, int l, int r){
		int mid = l + r >> 1;
		if(tag[p].ad) pushAdd(ls(p), l, mid, tag[p].ad), pushAdd(rs(p), mid + 1, r, tag[p].ad);
		if(tag[p].mx != -llinf) pushMax(ls(p), tag[p].mx), pushMax(rs(p), tag[p].mx);
		if(tag[p].mn != llinf) pushMin(ls(p), tag[p].mn), pushMin(rs(p), tag[p].mn);
		tag[p].ad = 0, tag[p].mx = -llinf, tag[p].mn = llinf;
	}
	void add(int L, int R, ll x, int p, int l, int r){
		if(L > r || R < l) return;
		if(L <= l && R >= r) return pushAdd(p, l, r, x); 
		int mid = l + r >> 1;
		pushDown(p, l, r);
		add(L, R, x, ls(p), l, mid); add(L, R, x, rs(p), mid + 1, r);
		pull(p);
	}
	void toMin(int L, int R, ll x, int p, int l, int r){
		if(L > r || R < l || tr[p].mx <= x) return;
		if(L <= l && R >= r && tr[p].mx2 < x) return pushMin(p, x); 
		int mid = l + r >> 1;
		pushDown(p, l, r);
		toMin(L, R, x, ls(p), l, mid); toMin(L, R, x, rs(p), mid + 1, r);
		pull(p);
	}
	void toMax(int L, int R, ll x, int p, int l, int r){
		if(L > r || R < l || tr[p].mn >= x) return;
		if(L <= l && R >= r && tr[p].mn2 > x) return pushMax(p, x); 
		int mid = l + r >> 1;
		pushDown(p, l, r);
		toMax(L, R, x, ls(p), l, mid); toMax(L, R, x, rs(p), mid + 1, r);
		pull(p);
	}
	Node query(int L, int R, int p, int l, int r){
		if(L > r || R < l) return Node();
		if(L <= l && R >= r) return tr[p];
		int mid = l + r >> 1;
		pushDown(p, l, r);
		return query(L, R, ls(p), l, mid) + query(L, R, rs(p), mid + 1, r);
	}
	
public:
	SegmentTreeBeats (): n(0) {}
	SegmentTreeBeats (int _n, ll x){
		init(vector (_n + 1, x));
	}
	SegmentTreeBeats (vector <ll> vec){
		init(vec);
	}
	void init(vector <ll> vec){
		n = vec.size() - 1;
		tr.assign(4 << __lg(n), Node());
		tag.assign(4 << __lg(n), Tag());
		auto build = [&](auto&& build, int p, int l, int r) -> void {
			if(l == r){
				assert(l <= n);
				tr[p] = Node(vec[l]);
				return;
			}
			int mid = l + r >> 1;
			build(build, ls(p), l, mid);
			build(build, rs(p), mid + 1, r);
			pull(p);
		};
		build(build, 1, 1, n);
	}
	void add(int L, int R, ll x) {add(L, R, x, 1, 1, n);}
	void toMin(int L, int R, ll x) {toMin(L, R, x, 1, 1, n);}
	void toMax(int L, int R, ll x) {toMax(L, R, x, 1, 1, n);}
	Node query(int L, int R) {return query(L, R, 1, 1, n);}
};

void solve()
{
	int n; cin >> n;
	vector <ll> a(n + 1);
	for(int i = 1; i <= n; i ++) cin >> a[i];
	SegmentTreeBeats stb(a);
	int m; cin >> m;
	for(int i = 1; i <= m; i ++){
		int op; cin >> op;
		int l, r; cin >> l >> r;
		if(op >= 1 && op <= 3){
			ll x; cin >> x;
			if(op == 1) stb.add(l, r, x);
			else if(op == 2) stb.toMax(l, r, x);
			else if(op == 3) stb.toMin(l, r, x);
		}
		else{
			auto ans = stb.query(l, r);
			if(op == 4) cout << ans.sum << endl;
			else if(op == 5) cout << ans.mx << endl;
			else if(op == 6) cout << ans.mn << endl;
		}
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	
	int t = 1;
//	cin >> t; 
	while(t --) solve();
	
	return 0;
}
```



# 图论

## SPFA 判负环

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 2050
#define maxm 3050 
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int head[maxn], nxt[maxm << 1], to[maxm << 1], val[maxm << 1], cnt;
int dis[maxn], ncnt[maxn];
bool vis[maxn];
queue <int> q;

void add_edge(int u, int v, int w)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
	val[cnt] = w;
}

void clean()
{
	memset(dis, inf, sizeof(dis));
	memset(head, 0, sizeof(head));
	memset(ncnt, 0, sizeof(ncnt));
	memset(vis, false, sizeof(vis));
	while(q.size()) q.pop();
	cnt = 0;
}

bool spfa(int x)
{
	dis[x] = 0;
	q.push(x);
	++ ncnt[x];
	while(q.size())
	{
		int u = q.front(); q.pop();
		vis[u] = false;
		for(int i = head[u]; i; i = nxt[i])
		{
			int v = to[i], w = val[i];
			if(dis[u] + w < dis[v])
			{
				dis[v] = dis[u] + w;
				if(!vis[v])
				{
					q.push(v);
					vis[v] = true;
					if(++ ncnt[v] >= n) return true;
				}
			}
		}
	}
	return false;
}

void run()
{
	clean();
	cin >> n >> m;
	for(int i = 1; i <= m; i ++)
	{
		int u, v, w; cin >> u >> v >> w;
		if(w < 0) add_edge(u, v, w);
		else 
		{
			add_edge(u, v, w);
			add_edge(v, u, w);
		}
	}
	if(spfa(1)) cout << "YES" << endl;
	else cout << "NO" << endl;
	
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	int t = 1;
	cin >> t;
	while(t --) run();
	
	return 0;
}
/*
SPFA 判负环：
记录每个点的入队次数，当某个点超过 N-1 次说明有负环。 
*/
```

## 差分约束算法

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 6050
#define maxm 12050 
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int head[maxn], nxt[maxm], to[maxm], val[maxm], cnt; 
int dis[maxn], ncnt[maxn];
bool vis[maxn], check;
queue <int> q;

void add_edge(int u, int v, int w)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
	val[cnt] = w;
}

void spfa(int x)
{
	memset(dis, inf, sizeof(dis));
	dis[x] = 0;
	q.push(x); ++ ncnt[x];
	while(q.size())
	{
		int u = q.front(); q.pop();
		vis[u] = false;
		for(int i = head[u]; i; i = nxt[i])
		{
			int v = to[i], w = val[i];
			if(dis[u] + w < dis[v])
			{
				dis[v] = dis[u] + w;
				if(!vis[v])
				{
					vis[v] = true;
					q.push(v);
					if(++ ncnt[v] >= n + 1)
					{
						check = true;
						return;
					}
				}
			}
		}
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	memset(dis, -inf, sizeof(dis));
	cin >> n >> m;
	for(int i = 1; i <= m; i ++)
	{
		int u, v, w; cin >> u >> v >> w;
		add_edge(v, u, w);
	}
	for(int i = 1; i <= n; i ++)
		add_edge(0, i, 0);
	spfa(0);
	if(check) cout << "NO";
	else
		for(int i = 1; i <= n; i ++) cout << dis[i] << ' ';
	
	return 0;
}
/*
对于一组 x - y <= c
可看成 x <= y + c
这近似于最短路中的松弛三角不等式：dis[u] + w >= dis[v]
当 dis[v] > dis[u] + w，与条件矛盾，就调小 dis[v] 的值（松弛），满足条件。 
于是按 add_edge(y, x, c) 建图，再建立一个超级源点，连接所有点的边权为 0。 
跑 spfa 即可。不跑 dij 的原因是这里可能会矛盾（有负环）
最后的 dis 值就是解之一 
*/
```

## 缩点

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 10050
#define maxm 100050 
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int val[maxn];
int dfn[maxn], low[maxn], tim, belong[maxn];
int rd[maxn], dp[maxn], ans;
bool vis[maxn];
queue <int> q;
stack <int> s;

struct EDGE
{
	int head[maxn], nxt[maxm], to[maxm], cnt;
} e1, e2;

void add_edge(EDGE &E, int u, int v)
{
	E.nxt[++ E.cnt] = E.head[u];
	E.head[u] = E.cnt;
	E.to[E.cnt] = v;
}

void tarjan(int u)
{
	dfn[u] = low[u] = ++ tim;
	vis[u] = true;
	s.push(u);
	for(int i = e1.head[u]; i; i = e1.nxt[i])
	{
		int v = e1.to[i];
		if(!dfn[v])
		{
			tarjan(v);
			low[u] = min(low[u], low[v]);
		}
		if(vis[v]) low[u] = min(low[u], dfn[v]);
	}
	if(dfn[u] == low[u])
	{
		while(s.size())
		{
			int x = s.top(); s.pop();
			vis[x] = false;
			belong[x] = u;
			if(x == u) break;
			val[u] += val[x];
		}
	}
}

void topu(int x)
{
	q.push(x);
	dp[x] = val[x];
	while(q.size())
	{
		int u = q.front(); q.pop();
		ans = max(ans, dp[u]);
		for(int i = e2.head[u]; i; i = e2.nxt[i])
		{
			int v = e2.to[i];
			dp[v] = max(dp[v], dp[u] + val[v]);
			rd[v] --;
			if(rd[v] == 0) q.push(v);
		}
	}
}

void run()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i ++) cin >> val[i];
	for(int i = 1; i <= m; i ++)
	{
		int u, v; cin >> u >> v;
		add_edge(e1, u, v);
	}
	
	for(int i = 1; i <= n; i ++)
		if(!dfn[i]) tarjan(i);
	
//	for(int i = 1; i <= n; i ++) cout << belong[i] << ' ';
//	cout << endl;
	
	for(int k = 1; k <= n; k ++)
	{
		int u = belong[k];
		for(int i = e1.head[k]; i; i = e1.nxt[i])
		{
			int v = belong[e1.to[i]];
			if(u == v) continue;
			add_edge(e2, u, v);
			rd[v] ++;
		}
	}
	
	for(int i = 1; i <= n; i ++)
		if(i == belong[i] && !rd[i]) topu(i);
	
	cout << ans;
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	int t = 1;
//	cin >> t; 
	while(t --) run();
	
	return 0;
}
/*
tarjan 求出强连通分量后重新建图
然后 topu 跑 dp 解决

下面这种写法也许更容易理解和调试
  
void tarjan(int x)
{
	vis[x] = true;
	dfn[x] = low[x] = ++ tim;
	s.push(x);
	for(int i = e1.head[x]; i; i = e1.nxt[i]){
		int y = e1.to[i];
		if(!dfn[y]){
			tarjan(y);
			low[x] = min(low[x], low[y]);
		}
		if(vis[y]) low[x] = min(low[x], low[y]);
	}
	if(dfn[x] == low[x]){
		++ kn;
		while(s.size()){
			int y = s.top(); s.pop();
			vis[y] = false;
			belong[y] = kn;
			vol[kn] += w[y], val[kn] += v[y];
			if(y == x) break;
		}
	}
}
*/
```

## 割点

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 20005
#define maxm 200050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int head[maxn], nxt[maxm], to[maxm], cnt;
int dfn[maxn], low[maxn], tim;
set <int> cut;

void add_edge(int u, int v)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

void tarjan(int x, int s)
{
	int son = 0;
	dfn[x] = low[x] = ++ tim;
	for(int i = head[x]; i; i = nxt[i]){
		int y = to[i];
		if(!dfn[y]){
			tarjan(y, s);
			low[x] = min(low[x], low[y]);
			if(low[y] >= dfn[x] && x != s) cut.insert(x);
			else if(x == s) son ++;
		}
		else low[x] = min(low[x], dfn[y]);
	}
	if(x == s && son >= 2) cut.insert(s);
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	
	int n, m; cin >> n >> m;
	for(int i = 1; i <= m; i ++){
		int u, v; cin >> u >> v;
		add_edge(u, v); add_edge(v, u);
	}
	for(int i = 1; i <= n; i ++){
		if(!dfn[i]) tarjan(i, i);
	}
	cout << cut.size() << endl;
	for(int e : cut) cout << e << ' ';
	
	return 0;
}
/*
  1. 与缩点不同，在找到已有 dfn 值的点时，更新为 low[x] = min(low[x], dfn[y]);
  2. 某个割点可能会被多次统计，所以要去重。这里用了 set
 */
```

## 桥

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 20005
#define maxm 200050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int head[maxn], nxt[maxm], to[maxm], cnt;
int dfn[maxn], low[maxn], tim, fa[maxn];
vector <pair <int, int> > bridges;

void add_edge(int u, int v)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

void tarjan(int x, int s)
{
	int son = 0;
	dfn[x] = low[x] = ++ tim;
	for(int i = head[x]; i; i = nxt[i]){
		int y = to[i];
		if(!dfn[y]){
			fa[y] = x;
			tarjan(y, s);
			low[x] = min(low[x], low[y]);
			if(low[y] > dfn[x]) bridges.emplace_back(x, y);
		}
		else if(fa[x] != y) 
			low[x] = min(low[x], dfn[y]);
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	
	int n, m; cin >> n >> m;
	for(int i = 1; i <= m; i ++){
		int u, v; cin >> u >> v;
		add_edge(u, v); add_edge(v, u);
	}
	for(int i = 1; i <= n; i ++){
		if(!dfn[i]) tarjan(i, i);
	}
	cout << bridges.size() << endl;
	for(auto e : bridges) cout << e.first << "-" << e.second << endl;
	
	return 0;
}
```

## 点双连通分量

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

vi adj[N];
int dfn[N], low[N], dfc, kn;
bool vis[N];
stack <int> stk;
int root;
vi col[N];

void tarjan(int p)
{
	dfn[p] = low[p] = ++ dfc;
	if(p == root && !adj[p].size()) {col[++ kn].push_back(p); return;}
	stk.push(p);
	vis[p] = true;
	for(int s : adj[p]){
		if(!dfn[s]){
			tarjan(s);
			low[p] = min(low[p], low[s]);
			if(low[s] >= dfn[p]){
				kn ++;
				while(stk.size()){
					int x = stk.top(); stk.pop();
					col[kn].push_back(x);
					if(x == s) break;
				}
				col[kn].push_back(p);
			}
		}
		else low[p] = min(low[p], dfn[s]);
	}
}

void solve()
{
	int n, m; cin >> n >> m;
	for(int i = 1; i <= m; i ++){
		int u, v; cin >> u >> v;
		if(u == v) continue;
		adj[u].push_back(v), adj[v].push_back(u);
	}
	for(int i = 1; i <= n; i ++){
		if(!dfn[i]){
			root = i; tarjan(i);
		}
	}
	cout << kn << endl;
	for(int i = 1; i <= kn; i ++){
		cout << col[i].size() << ' ';
		for(int e : col[i]) cout << e << ' ';
		cout << endl;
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
```

## 边双连通分量

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 4000060 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, m;
int head[maxn], nxt[maxm], to[maxm], cnt = 0, oth[maxm];
int dfn[maxn], low[maxn], tim, kn;
bool vis[maxn];
stack <int> s;
vi belong[maxn];

void add_edge(int u, int v)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

void tarjan(int x, int le)
{
	dfn[x] = low[x] = ++ tim;
	vis[x] = true;
	s.push(x);
	for(int i = head[x]; i; i = nxt[i]){
		int y = to[i];
		if(i == oth[le]) continue;
		if(!dfn[y]){
			tarjan(y, i);
			low[x] = min(low[y], low[x]);
		}
		if(vis[y]){
			low[x] = min(dfn[y], low[x]);
		}
	}
	
	if(dfn[x] == low[x]){
		kn ++;
		while(s.size()){
			int y = s.top(); s.pop();
			belong[kn].push_back(y);
			vis[y] = false;
			if(x == y) break;
		}
	}
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i <= m; i ++){
		int u, v; cin >> u >> v;
		add_edge(u, v);
		add_edge(v, u);
		oth[cnt] = cnt - 1; oth[cnt - 1] = cnt;
	}
	for(int i = 1; i <= n; i ++){
		if(!dfn[i]) tarjan(i, 0);
	}
	cout << kn << endl;
	for(int i = 1; i <= kn; i ++){
		cout << belong[i].size() << ' ';
		for(int e : belong[i]) cout << e << ' ';
		cout << endl;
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
```

## 2-SAT

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 1000050
#define maxm 1000050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int head[maxn << 1], nxt[maxm << 1], to[maxm << 1], cnt;
int dfn[maxn << 1], low[maxn << 1], col[maxn << 1], tim, kn;
bool vis[maxn << 1];
stack <int> s;

void add_edge(int u, int v)
{
	nxt[++ cnt] = head[u];
	head[u] = cnt;
	to[cnt] = v;
}

void tarjan(int x)
{
	dfn[x] = low[x] = ++ tim;
	vis[x] = true;
	s.push(x);
	for(int i = head[x]; i; i = nxt[i]){
		int y = to[i];
		if(!dfn[y]){
			tarjan(y);
			low[x] = min(low[x], low[y]);
		}
		if(vis[y]) low[x] = min(low[x], dfn[y]);
	}
	if(dfn[x] == low[x]){
		kn ++;
		while(s.size()){
			int y = s.top(); s.pop();
			vis[y] = false;
			col[y] = kn;
			if(x == y) break;
		}
	}
}

void solve()
{
	int n, m; cin >> n >> m;
	for(int i = 1; i <= m; i ++){
		int a, va, b, vb; cin >> a >> va >> b >> vb;
//		add_edge(a + n * (va ^ 1), b + n * (vb & 1)); //(1)
//		add_edge(b + n * (vb ^ 1), a + n * (va & 1));
		
		add_edge(a + n * (va & 1), b + n * (vb ^ 1)); //(2)
		add_edge(b + n * (vb & 1), a + n * (va ^ 1));
	}
	for(int i = 1; i <= 2 * n; i ++){
		if(!dfn[i]) tarjan(i);
	}
	for(int i = 1; i <= n; i ++){
		if(col[i] == col[n + i]) {cout << "IMPOSSIBLE"; return;}
	}
	cout << "POSSIBLE\n";
	for(int i = 1; i <= n; i ++){
//		cout << (col[i] > col[i + n]) << ' '; //(1)
		cout << (col[i] < col[i + n]) << ' '; //(2)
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
  a 1 b 1 -- !a -> b, !b -> a
  a 1 b 0 -- !a -> !b, b -> a
  a 0 b 0 -- a -> !b, b -> !a
  a 0 b 1 -- a -> b, !b -> !a
  A->B 这样连边的含义为，如果满足 A，则 B 一定要满足。
  所以为满足正确性，染色应该取拓扑序更大的
  而 tarjan 过程中，缩点的编号其实是个反拓扑序
  所以染色取编号更小的
  col[true] < col[false] 取 true，否则选 false
  
  add_edge(a + n * (va & 1), b + n * (vb ^ 1));
  add_edge(b + n * (vb & 1), a + n * (va ^ 1));
 */
```

## 线段树优化建图

```cpp
#include<bits/stdc++.h>
#define inf 1 << 30
#define llinf 1ll << 60
#define maxn 100050
#define maxm 100050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int n, q, s;
int roota, rootb;
int ls[maxn << 4], rs[maxn << 4], tot;

vector <pair <int, int> > G[maxn << 4];

void add_edge(int u, int v, int w)
{
	G[u].push_back({v, w});
}

void buildin(int &p, int l = 1, int r = n)
{
	if(l == r){
		p = l;
		return;
	}
	p = ++ tot;
	int mid = (l + r) >> 1;
	buildin(ls[p], l, mid);
	buildin(rs[p], mid + 1, r);
	add_edge(ls[p], p, 0), add_edge(rs[p], p, 0);
}

void buildout(int &p, int l = 1, int r = n)
{
	if(l == r){
		p = l;
		return;
	}
	p = ++ tot;
	int mid = (l + r) >> 1;
	buildout(ls[p], l, mid);
	buildout(rs[p], mid + 1, r);
	add_edge(p, ls[p], 0), add_edge(p, rs[p], 0);
}

void init()
{
	tot = n;
	buildout(roota); buildin(rootb);
}

void modify(int u, int ql, int qr, int w, bool type, int p, int l = 1, int r = n)
{
	if(ql <= l && qr >= r){
		if(!type) add_edge(u, p, w);
		else add_edge(p, u, w);
		return;
	}
	int mid = (l + r) >> 1;
	if(ql <= mid) modify(u, ql, qr, w, type, ls[p], l, mid);
	if(qr > mid) modify(u, ql, qr, w, type, rs[p], mid + 1, r);
}

void modify2(int la, int ra, int lb, int rb, int w)
{
	int p = ++ tot;
	modify(p, la, ra, w, true, rootb);
	modify(p, lb, rb, 0, false, roota);
}

ll dis[maxn << 4];
bool vis[maxn << 4];
priority_queue <pair <ll, int> > pq;

void dij()
{
	memset(dis, -1, sizeof(dis));
	pq.push({0, s});
	dis[s] = 0;
	while(pq.size()){
		int x = pq.top().second; pq.pop();
		if(vis[x]) continue;
		vis[x] = true;
		for(auto [y, w] : G[x]){
			if(dis[y] == -1 || dis[y] > dis[x] + w){
				dis[y] = dis[x] + w;
				pq.push({-dis[y], y});
			}
		}
	}
}

void solve()
{
	cin >> n >> q >> s;
	init();
	for(int i = 1; i <= q; i ++){
		int op; cin >> op;
		if(op == 1){
			int u, v, w; cin >> u >> v >> w;
			add_edge(u, v, w);
		}
		else if(op == 4){
			int la, ra, lb, rb, w; cin >> la >> ra >> lb >> rb >> w;
			modify2(la, ra, lb, rb, w);
		}
		else{
			int u, l, r, w; cin >> u >> l >> r >> w;
			modify(u, l, r, w, (op == 2) ? false : true, (op == 2) ? roota : rootb);
		}
	}
	dij();
	for(int i = 1; i <= n; i ++){
		cout << dis[i] << ' ';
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
```

## 无向图三元环计数

```cpp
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
	int n, m; cin >> n >> m;
	
	vvi adj(n + 1);
	vector <pair <int, int> > edges(m + 1);
	vi deg(n + 1, 0);
	for(int i = 1; i <= m; i ++){
		int u, v; cin >> u >> v;
		edges.push_back({u, v});
		deg[u] ++, deg[v] ++;
	}
	for(auto [u, v] : edges){
		if((deg[u] == deg[v] && u > v) || deg[u] > deg[v]) swap(u, v);
		adj[u].push_back(v);
	}
	vector <bool> vis(n + 1, false);
	int tot = 0;
	for(int u = 1; u <= n; u ++){
		for(int v : adj[u]) vis[v] = true;
		for(int v : adj[u]){
			for(int w : adj[v]){
				if(vis[w]) tot ++;
			}
		}
		for(int v : adj[u]) vis[v] = false;
	}
	cout << tot << endl;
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
```



## 有向图欧拉路径

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class DirectedEulerPath { //有向图点序列欧拉路径，点序列字典序最小
public:
	DirectedEulerPath(int n) : n(n), graph(n + 1), in_deg(n + 1), out_deg(n + 1) {}
	
	void addEdge(int u, int v) {
		graph[u].push_back(v);
		out_deg[u]++;
		in_deg[v]++;
	}
	
	vector<int> findEulerPath() {
		// 为了字典序最小，先排序邻接表
		for (int i = 1; i <= n; ++i)
			sort(graph[i].rbegin(), graph[i].rend()); // 逆序堆栈式 dfs
		
		int start = -1, end = -1;
		for (int i = 1; i <= n; ++i) {
			if (out_deg[i] == in_deg[i] + 1) {
				if (start == -1) start = i;
				else return {}; // 多于一个起点
			} else if (in_deg[i] == out_deg[i] + 1) {
				if (end == -1) end = i;
				else return {}; // 多于一个终点
			} else if (in_deg[i] != out_deg[i]) {
				return {};
			}
		}
		
		if (start == -1) {
			for (int i = 1; i <= n; ++i) {
				if (!graph[i].empty()) {
					start = i;
					break;
				}
			}
		}
		
		if (start == -1) return {}; // 没有边
		
		dfs(start);
		reverse(path.begin(), path.end());
		
		// 检查是否使用了所有边
		int total_edges = accumulate(out_deg.begin(), out_deg.end(), 0);
		if ((int)path.size() != total_edges + 1)
			return {};
		
		return path;
	}
	
private:
	int n;
	vector<vector<int>> graph;
	vector<int> in_deg, out_deg;
	vector<int> path;
	
	void dfs(int u) {
		while (!graph[u].empty()) {
			int v = graph[u].back();
			graph[u].pop_back();
			dfs(v);
		}
		path.push_back(u);
	}
};


void solve()
{
	int n, m; cin >> n >> m;
	DirectedEulerPath ep(n);
	for(int i = 1; i <= m; i ++){
		int u, v; cin >> u >> v;
		ep.addEdge(u, v);
	}
	vector <int> path = ep.findEulerPath();
	if(path.empty()) cout << "No" << endl;
	else{
		for(int e : path) cout << e << ' ';
		cout << endl;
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
```



## 经典问题：存在欧拉路径的无向图拆环

使用 tarjan 类似思想，开栈进行拆环。例题为洛谷 [P3520 [POI 2011] SMI-Garbage]([P3520 [POI 2011\] SMI-Garbage - 洛谷](https://www.luogu.com.cn/problem/P3520))。

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 1e5 + 5, M = 1e6 + 5;

int n, m; 
vector <array <int, 2> > adj[N];
int deg[N];
int edge_id = 0;
bool used[M];

vector <vector <int> > cyc;
bool vis[N];
stack <int> stk;
bool instk[N];

void dfs(int u)
{
	vis[u] = true;
	while(adj[u].size()){
		auto [v, id] = adj[u].back(); adj[u].pop_back();
		if(used[id]) continue;
		used[id] = true;
		dfs(v);
	}
	if(instk[u]){
		vector <int> vec = {u};
		while(stk.size()){
			int v = stk.top(); stk.pop();
			instk[v] = false;
			vec.push_back(v);
			if(u == v) break;
		}
		cyc.push_back(vec);
	}
	stk.push(u);
	instk[u] = true;
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i <= m; i ++){
		int u, v, s, t; cin >> u >> v >> s >> t;
		if(s != t){
			edge_id ++;
			adj[u].push_back({v, edge_id}), adj[v].push_back({u, edge_id});
			deg[u] ++, deg[v] ++;
		}
	}
	for(int i = 1; i <= n; i ++){
		if(deg[i] & 1){
			cout << "NIE" << endl;
			return;
		}
	}
	for(int i = 1; i <= n; i ++){
		if(deg[i] && !vis[i]){
			dfs(i);
		}
	}
	
	cout << cyc.size() << endl;
	for(auto &vec : cyc){
		cout << vec.size() - 1 << ' ';
		for(int e : vec){
			cout << e << ' ';
		}
		cout << endl;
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
```



# 网络流

## 最大流

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class MaxFlow {
	using i64 = int64_t;
	
	struct Edge {
		int to, rev;                   // rev 是反向边在邻接表中的下标
		i64 cap;                       // 剩余容量
		Edge(int to, int rev, i64 cap) : to(to), rev(rev), cap(cap) {}
	};
	
	int n;                             // 节点个数
	vector<vector<Edge>> G;            // 邻接表
	vector<int> level;                 // 分层图中的层数
	vector<int> cur;                   // 当前弧优化
	
	// 构建分层图
	bool bfs(int s, int t) {
		level.assign(n + 1, -1);
		queue<int> que;
		level[s] = 0;
		que.push(s);
		while (!que.empty()) {
			int v = que.front(); que.pop();
			for (auto &e : G[v]) {
				if (e.cap > 0 && level[e.to] < 0) {
					level[e.to] = level[v] + 1;
					que.push(e.to);
				}
			}
		}
		return level[t] != -1;
	}
	
	// 在分层图上增广
	i64 dfs(int v, int t, i64 upTo) {
		if (v == t) return upTo;
		for (int &i = cur[v]; i < (int)G[v].size(); ++i) {
			Edge &e = G[v][i];
			if (e.cap > 0 && level[v] < level[e.to]) {
				i64 d = dfs(e.to, t, min(upTo, e.cap));
				if (d > 0) {
					e.cap -= d;
					G[e.to][e.rev].cap += d;
					return d;
				}
			}
		}
		return 0;
	}
	
public:
	MaxFlow(int n_) : n(n_), G(n_ + 1) {}
	
	// 添加从 from 到 to 的容量为 cap 的边
	void addEdge(int from, int to, i64 cap) {
		G[from].emplace_back(to, G[to].size(), cap);
		G[to].emplace_back(from, G[from].size() - 1, 0); // 反向边初始容量为 0
	}
	
	// 求 s 到 t 的最大流
	i64 dinic(int s, int t) {
		i64 flow = 0;
		const i64 INF = 1LL << 60;
		while (bfs(s, t)) {
			cur.assign(n + 1, 0);
			i64 f;
			while ((f = dfs(s, t, INF)) > 0) {
				flow += f;
			}
		}
		return flow;
	}
};

void solve()
{
	int n, m, s, t; cin >> n >> m >> s >> t;
	
	MaxFlow MF(n);
	
	for(int i = 1; i <= m; i ++){
		int u, v, w; cin >> u >> v >> w;
		MF.addEdge(u, v, w);
	}

	cout << MF.dinic(s, t) << endl;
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
```

## 费用流

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class MinCostMaxFlow {
private:
	using i64 = int64_t;
	static constexpr i64 INF = 1e18;
	
	struct Edge {
		int to, rev;
		i64 cap, cost;
		Edge(int to, int rev, i64 cap, i64 cost) : to(to), rev(rev), cap(cap), cost(cost) {}
	};
	
	int n;
	vector<vector<Edge>> G;
	vector<i64> dist;
	vector<int> cur;       // 当前弧
	vector<bool> vis;      // vis 在 bfs 和 dfs 中复用
	
	bool spfa(int s, int t) {
		dist.assign(n + 1, INF);
		queue<int> q;
		dist[s] = 0;
		q.push(s);
		vis[s] = true;
		
		while (!q.empty()) {
			int u = q.front(); q.pop();
			vis[u] = false;
			for (auto &e : G[u]) {
				if (e.cap > 0 && dist[e.to] > dist[u] + e.cost) {
					dist[e.to] = dist[u] + e.cost;
					if (!vis[e.to]) {
						q.push(e.to);
						vis[e.to] = true;
					}
				}
			}
		}
		vis.assign(n + 1, false);
		return dist[t] != INF;
	}
	
	i64 dfs(int u, int t, i64 flow) {
		if (u == t) return flow;
		vis[u] = true;
		i64 res = 0;
		for (int &i = cur[u]; i < (int)G[u].size(); i++) {
			auto &e = G[u][i];
			if (e.cap > 0 && !vis[e.to] && dist[e.to] == dist[u] + e.cost) {
				i64 f = dfs(e.to, t, min(flow - res, e.cap));
				if (f > 0) {
					e.cap -= f;
					G[e.to][e.rev].cap += f;
					res += f;
					if (res == flow) break;
				}
			}
		}
		vis[u] = false;
		return res;
	}
	
public:
	MinCostMaxFlow(int n_) : n(n_), G(n_ + 1) {}
	
	void addEdge(int from, int to, i64 cap, i64 cost) {
		G[from].emplace_back(to, G[to].size(), cap, cost);
		G[to].emplace_back(from, G[from].size() - 1, 0, -cost);
	}
	
	pair<i64, i64> dinic(int s, int t) {
		i64 maxflow = 0, mincost = 0;
		vis.assign(n + 1, false);
		while (spfa(s, t)) {
			cur.assign(n + 1, 0);
			i64 f;
			while((f = dfs(s, t, INF)) > 0){
				maxflow += f;
				mincost += f * dist[t];
			}
		}
		return {maxflow, mincost};
	}
};

void solve()
{
	int n, m, s, t; cin >> n >> m >> s >> t;
	
	MinCostMaxFlow MCMF(n);
	
	for(int i = 1; i <= m; i ++){
		int u, v, w, c; cin >> u >> v >> w >> c;
		MCMF.addEdge(u, v, w, c);
	}
	
	auto [mxflow, mncost] = MCMF.dinic(s, t);
	cout << mxflow << ' ' << mncost << endl;
	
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
```

## 有源汇有上下界最大流

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 3e2 + 5, M = 1e5 + 5;

int n, m, s, t;
struct Edge
{
	int to, val, nxt;
} edges[M]; int head[N], cnt = 1;

void add(int u, int v, int w)
{
	edges[++ cnt] = {v, w, head[u]};
	head[u] = cnt;
}

void add_edge(int u, int v, int w)
{
	add(u, v, w); 
	add(v, u, 0);
}

int cur[N], lv[N];

bool bfs()
{
	memset(lv, -1, sizeof(lv));
	memcpy(cur, head, sizeof(head));
	queue <int> q;
	q.push(s);
	lv[s] = 0;
	while(q.size()){
		int u = q.front(); q.pop();
		for(int i = head[u]; i; i = edges[i].nxt){
			int v = edges[i].to, w = edges[i].val;
			if(w > 0 && lv[v] == -1){
				q.push(v);
				lv[v] = lv[u] + 1;
			}
		}
	}
	return lv[t] != -1;
}

int dfs(int u = s, int flow = inf)
{
	if(u == t) return flow;
	int rmn = flow; //remain：当前流量余量
	for(int i = cur[u]; i && rmn; i = edges[i].nxt){
		cur[u] = i;
		int v = edges[i].to, w = edges[i].val;
		if(w > 0 && lv[v] == lv[u] + 1){
			int c = dfs(v, min(rmn, w));
			rmn -= c;
			edges[i].val -= c;
			edges[i ^ 1].val += c;
		}
	}
	return flow - rmn; //返回传递出去的量
}

int dinic()
{
	int mxflow = 0;
	while(bfs()){
		mxflow += dfs();
	}
	return mxflow;
}

int in[N], out[N];

void solve()
{
	int s1, t1;
	cin >> n >> m >> s1 >> t1;
	for(int i = 1; i <= m; i ++){
		int u, v, lb, ub; cin >> u >> v >> lb >> ub;
		add_edge(u, v, ub - lb); //作差网络
		in[v] += lb, out[u] += lb;
	}
	add_edge(t1, s1, inf);
	s = n + 1, t = n + 2;
	for(int i = 1; i <= n; i ++){
		if(in[i] > out[i]){
			add_edge(s, i, in[i] - out[i]);
		}
		else if(in[i] < out[i]){
			add_edge(i, t, out[i] - in[i]);
		}
	}
	dinic(); //跑一遍可行流
	for(int i = head[s]; i; i = edges[i].nxt){
		if(edges[i].val){
			cout << "please go home to sleep" << endl;
			return;
		}
	}
	s = s1, t = t1;
	int flow = 0;
	for(int i = head[t]; i; i = edges[i].nxt){
		if(edges[i].to == s){ //可行流，即 t->s 附加边的流量
			flow = edges[i ^ 1].val;
			edges[i ^ 1].val = 0; //删去附加边
		}
	}
	cout << flow + dinic() << endl; //榨干残余流量得到最大流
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
```

# 数论

## 线性筛

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f

using namespace std;

bool numlist[100000080];
int pri[10000060];

void GetPrime(int n)
{
	int cnt = 0;
	for(int i = 2; i <= n; i ++)
	{
		if(!numlist[i]) pri[++ cnt] = i;
		for(int j = 1; j <= cnt && pri[j] * i <= n; j ++)
		{
			numlist[pri[j] * i] = true;
			if(i % pri[j] == 0) break;
		}
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int n, q; 
	cin >> n >> q;
	GetPrime(n);
	while(q --)
	{
		int k; cin >> k;
		cout << pri[k] << '\n';
	}
	return 0;
}
```

## 逆元递推

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 4000006
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

int n, p;
ll inv[maxn];

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> p;
	inv[1] = 1; cout << 1 << endl;
	for(int i = 2; i <= n; i ++)
	{
		inv[i] = (p - p / i) * inv[p % i] % p;
		cout << inv[i] << endl;
	}
	
	return 0;
}
```

## exgcd

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

int a, b, x, y; 

void exgcd(int a, int b, int &x, int &y) //简写 
{
	if(b == 0) x = 1, y = 0;
	else exgcd(b, a % b, y, x), y -= a / b * x;
} 

void _exgcd(int &x, int &y, int a, int b)  
{
    if(b == 0)
    {
        x = 1, y = 0;
        return;
    }
    _exgcd(x, y, b, a % b);
    int t = x;
    x = y;
    y = t - a / b * y;
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> a >> b;
	exgcd(a, b, x, y);
	cout << x << ' ' << y;
	
	return 0;
}
/*
exgcd，扩展欧几里得，用来求形如 ax + by = gcd(a, b) 的方程的一组数解 

推论过程如下： 
-1. b = 0，gcd(a, b) = a，此时 x = 1, y = 0;
-2. b != 0，考虑到 gcd(a, b) = gcd(b, a % b)，可以先求 bx + (a % b)y = gcd(b, a % b) 再代回去。

ax + by = gcd(a, b) = gcd(b, a % b) = bx0 + (a % b)y0
由 a % b = a - (a / b) * b 
ax + by = bx0 + (a % b)y0 = bx0 + (a - a / b * b)y0 = bx0 + ay0 - (a / b)by0 = ay0 + b(x0 - (a / b)y0)
故 x = y0, y = (x0 - (a / b)y0) 

代码用递归解决即可 

参考：https://www.cnblogs.com/juruo-zzt/p/exgcd.html
*/
```

## 欧拉函数

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 10000050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

bool numlist[maxn];
int pri[maxn], phi[maxn], cnt;

void init(int n)
{
	phi[1] = numlist[1] = 1;
	for(int i = 2; i <= n; i ++){
		if(!numlist[i]) pri[++ cnt] = i, phi[i] = i - 1;
		for(int j = 1; j <= cnt && i * pri[j] <= n; j ++){
			numlist[i * pri[j]] = true;
			if(i % pri[j] == 0){
				phi[i * pri[j]] = phi[i] * pri[j]; //性质2
				break;
			}
			else phi[i * pri[j]] = phi[i] * phi[pri[j]]; //性质3
		}
	}
}

void solve()
{
	int n; cin >> n;
	init(n);
	for(int i = 1; i <= n; i ++) cout << phi[i] << endl;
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
  欧拉函数三个性质：
  1. 若 p 为质数，phi[p] = p^{n-1} (p - 1)
  2. 若 a | x，则 phi[ax] = a * phi[x]
  3. 若 a, b 互质，则 phi[ab] = phi[a] * phi[b]
  结合线性筛，可使求 phi[1...n] 复杂度降至 O(n)
  
int phi(int x)
{
	int res = x;
	for(int i = 2; i <= sqrt(x); i ++){
		if(x % i == 0) res = res / i * (i - 1);
		while(x % i == 0) x /= i;
	}
	if(x > 1) res = res / x * (x - 1);
	return res;
}
 */
```

 ## 扩展欧拉定理

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

ll phi(ll x)
{
	ll res = x;
	for(int i = 2; i <= sqrt(x); i ++){
		if(x % i == 0) res = res / i * (i - 1);
		while(x % i == 0) x /= i;
	}
	if(x > 1) res = res / x * (x - 1);
	return res;
}

ll read(int mod)
{
	ll x = 0; bool f = 0;
	char ch = getchar();
	while(!isdigit(ch)) ch = getchar();
	while(isdigit(ch)){
		x = x * 10 + ch - '0';
		if(x >= mod) f = 1;
		x %= mod;
		ch = getchar();
	}
	if(f) x += mod;
	return x;
}

ll qpow(ll b, ll p, int mod)
{
	ll res = 1;
	while(p){
		if(p & 1) res = res * b % mod;
		p >>= 1;
		b = b * b % mod;
	}
	return res;
}

void solve()
{
	ll a, m; scanf("%lld%lld", &a, &m);
	//用 cin 貌似会出现奇怪的问题
	ll b = read(phi(m));
	cout << qpow(a, b, m);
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
  求 a^b % m
  b 巨大
 */
```

## 线性基

```cpp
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
```

# 字符串

## 哈希

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

class Hash
{
private:
	using ull = unsigned long long;
	int n;
	ull base = 167, hmod = 998244353;
	vector <ull> hs, rhs, p;
public:
	Hash() {}
	Hash(string s){
		init(s);
	};
	Hash(string s, ull a, ull b){
		base = a, hmod = b;
		init(s);
	}
	void init(string s){
		n = s.size();
		s = " " + s;
		hs.resize(n + 1), rhs.resize(n + 1), p.resize(n + 1);
		p[0] = 1;
		for(int i = 1; i <= n; i ++) hs[i] = (hs[i - 1] * base + s[i]) % hmod;
		for(int i = 1, j = n; i <= n; i ++, j --) rhs[i] = (rhs[i - 1] * base + s[j]) % hmod;
		for(int i = 1; i <= n; i ++) p[i] = p[i - 1] * base % hmod;	
	}
	ull hs_get(int l, int r){
		return (hs[r] + hmod - hs[l - 1] * p[r - l + 1] % hmod) % hmod;
	}
	ull rhs_get(int l, int r){
		int tl = n - r + 1, tr = n - l + 1;
		return (rhs[tr] + hmod - rhs[tl - 1] * p[tr - tl + 1] % hmod) % hmod;
	}
	bool ispal(int l, int r){
		return hs_get(l, r) == rhs_get(l, r);
	}
};

void solve()
{
	int n, m; cin >> n >> m;
	string s; cin >> s;
	Hash hs(s);
	for(int i = 1; i <= m; i ++){
		int l, r; cin >> l >> r;
//		cout << (hs.ispal(l, r) ? "Yes" : "No") << endl;
		cout << hs.hs_get(l, r) << ' ' << hs.rhs_get(l, r) << endl;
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
1 7
 */
```

## manacher

```cpp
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
```

## KMP

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	int n, m;
	string p, s;
	cin >> n >> m >> p >> s;
	p = " " + p, s = " " + s;
	vi ne(n + 1, 0);
	for(int i = 2, j = 0; i <= n; i ++){
		while(j && p[i] != p[j + 1]) j = ne[j];
		if(p[i] == p[j + 1]) j ++;
		ne[i] = j;
	}
	for(int i = 1, j = 0; i <= m; i ++){
		while(j && s[i] != p[j + 1]) j = ne[j];
		if(s[i] == p[j + 1]) j ++;
		if(j == n){
			cout << i - n << ' ';
			j = ne[j];
		}
	}
	
	return 0;
}
/*
  KMP 详解好文：https://zhuanlan.zhihu.com/p/576363046
  8 12
  abceabcd
  abceabceabcd
  
  abceabceabcd
  abceabcd
  ....abceabcd
 */
```

## 字典树

```cpp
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
```

## AC 自动机

```cpp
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
```

## AC 自动机拓扑优化版

```cpp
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
```

# 计算几何

## 扫描线

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 1e5 + 5, M = 2e5 + 5;

int n;

struct Line{
	int l, r, h;
	bool type;
	bool operator < (const Line &A){
		return h < A.h;
	}
} line[N << 1];

int X[N << 1];
int mxp = 0;

struct Node{
	int l, r, cnt;
	ll len;
} tr[N << 3];

int ls(int p) {return p << 1;}
int rs(int p) {return p << 1 | 1;}

void pushup(int p)
{
	if(tr[p].cnt) tr[p].len = X[tr[p].r + 1] - X[tr[p].l];
	else if(tr[p].l != tr[p].r) tr[p].len = tr[ls(p)].len + tr[rs(p)].len;
	else tr[p].len = 0;
}

void build(int p, int l, int r)
{
	tr[p] = {l, r, 0, 0};
	if(l == r) return;
	int mid = l + r >> 1;
	build(ls(p), l, mid);
	build(rs(p), mid + 1, r);
}

void update(int p, int l, int r, int k)
{
	if(tr[p].l >= l && tr[p].r <= r){
		tr[p].cnt += k;
		pushup(p);
		return;
	}
	int mid = tr[p].l + tr[p].r >> 1;
	if(l <= mid) update(ls(p), l, r, k);
	if(r > mid) update(rs(p), l, r, k);
	pushup(p);
}

void solve()
{
	cin >> n;
	for(int i = 1; i <= n; i ++){
		int xa, ya, xb, yb; cin >> xa >> ya >> xb >> yb;
		if(ya > yb) swap(ya, yb);
		if(xa > xb) swap(xa, xb);
		X[i + i - 1] = xa, X[i + i] = xb;
		line[i + i - 1] = {xa, xb, ya, true};
		line[i + i] = {xa, xb, yb, false};
	}
	sort(line + 1, line + n + n + 1);
	sort(X + 1, X + n + n + 1);
	
	int tot = unique(X + 1, X + n + n + 1) - X - 1;
	map <int, int> mp;
	for(int i = 1; i <= tot; i ++) mp[X[i]] = i;
	
	build(1, 1, tot - 1);
	ll ans = 0;
	for(int i = 1; i < n + n; i ++){
		update(1, mp[line[i].l], mp[line[i].r] - 1, (line[i].type ? 1 : -1));
		ans += tr[1].len * (line[i + 1].h - line[i].h);
	}
	cout << ans << endl;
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
```

## 平面最近点对

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 4e5 + 5, M = 2e5 + 5;

int n;
array <ll, 2> p[N], q[N];

ll squa(ll x) {return x * x;}

ll dist(array <ll, 2> A, array <ll, 2> B)
{
	return squa(A[0] - B[0]) + squa(A[1] - B[1]);
}

ll dfs(int l, int r)
{
	if(l == r) return llinf;
	ll d = llinf;
	int mid = l + r >> 1;
	array <ll, 2> pmid = p[mid];
	d = min(dfs(l, mid), dfs(mid + 1, r));
	vector <array <ll, 2> > t;
	int pl = l, pr = mid + 1;
	for(int i = l; i <= r; i++){
		if(pl > mid) q[i] = p[pr++];
		else if(pr > r) q[i] = p[pl++];
		else if(p[pl][1] < p[pr][1]) q[i] = p[pl++];
		else if(p[pl][1] >= p[pr][1]) q[i] = p[pr++];
	}
	for(int i = l; i <= r; i++) p[i] = q[i];
	
	for(int i = l; i <= r; i++){
		if(squa(pmid[0] - p[i][0]) < d) t.push_back(p[i]);
	}
	
	for(int i = 0; i < t.size(); i++){
		for(int j = i + 1; j < t.size() && squa(t[j][1] - t[i][1]) < d; j ++){
			d = min(d, dist(t[i], t[j]));
		}
	}
	return d;
}

void solve()
{
	cin >> n;
	for(int i = 1; i <= n; i++) cin >> p[i][0] >> p[i][1];
	sort(p + 1, p + 1 + n);
	cout << dfs(1, n) << endl;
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
  距离均经过平方处理
*/
```

# 杂项

## cdq 分治三维偏序

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

struct Node{
	int a, b, c, cnt, res;
	bool operator != (const Node &A) {
		if(a != A.a) return true;
		if(b != A.b) return true;
		if(c != A.c) return true;
		return false;
	}
} e[N], ue[N];

struct Fenwick{
	int n;
	vector <ll> a;
	Fenwick () {};
	Fenwick (int len){
		init(len);
	}
	void init(int len){
		n = len;
		a.resize(n + 1);
		for(int i = 1; i <= n; i ++) a[i] = 0;
	}
	int lowbit(int x) {return x & (-x);}
	void add(int x, ll k){
		for(; x <= n; x += lowbit(x)) a[x] += k;
	}
	ll qsum(int x){
		ll ret = 0;
		for(; x; x -= lowbit(x)) ret += a[x];
		return ret;
	}
} tr;

bool cmp1(Node A, Node B)
{
	if(A.a != B.a) return A.a < B.a;
	if(A.b != B.b) return A.b < B.b;
	return A.c < B.c;
}

bool cmp2(Node A, Node B)
{
	if(A.b != B.b) return A.b < B.b;
	return A.c < B.c;
}

int mp[N], ans[N];

void cdq(int l, int r)
{
	if(l == r){
		ue[l].res += ue[l].cnt - 1;
		return;
	}
	int mid = l + r >> 1;
	cdq(l, mid), cdq(mid + 1, r);
	sort(ue + l, ue + mid + 1, cmp2); sort(ue + mid + 1, ue + r + 1, cmp2);
	int i = l, j = mid + 1;
	for(; j <= r; j ++){
		while(i <= mid && ue[i].b <= ue[j].b) tr.add(ue[i].c, ue[i].cnt), i ++;
		ue[j].res += tr.qsum(ue[j].c);
	}
	for(int k = l; k < i; k ++) tr.add(ue[k].c, -ue[k].cnt);
}

void solve()
{
	int n, k; cin >> n >> k;
	
	for(int i = 1; i <= n; i ++){
		cin >> e[i].a >> e[i].b >> e[i].c;
	}
	sort(e + 1, e + n + 1, cmp1);
	int m = 0, t = 0;
	for(int i = 1; i <= n; i ++){
		++ t;
		if(e[i] != e[i + 1]){
			ue[++ m] = e[i];
			ue[m].cnt = t;
			t = 0;
		}
	}
	tr.init(k);
	cdq(1, m);
	for(int i = 1; i <= m; i ++) ans[ue[i].res] += ue[i].cnt;
	for(int i = 0; i < n; i ++) cout << ans[i] << endl;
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
```

## 决策单调性：分治

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

int n, m;
int sum[4005][4005];
int dp[805][4005];

void Read(int &x) 
{
	x = 0; int f = 1;
	char s = getchar();
	for(; s < '0' || s > '9'; s = getchar()) f = s == '-' ? -f : f;
	for(; s >= '0' && s <= '9'; s = getchar()) x = x * 10 + s - '0';
	x *= f;
}

int calc(int x, int y)
{
	return (sum[y][y] - sum[x - 1][y] - sum[y][x - 1] + sum[x - 1][x - 1]) / 2;
}

int w(int s, int j, int i)
{
	return dp[s - 1][j] + calc(j + 1, i);
}

void dfs(int s, int l = 1, int r = n, int optl = 1, int optr = n)
{
	if(l > r) return;
	int mid = l + r >> 1, opt = 0;
	for(int i = optl; i <= min(mid, optr); i ++){
		if(w(s, opt, mid) > w(s, i, mid)) opt = i;
	}
	dp[s][mid] = w(s, opt, mid);
	dfs(s, l, mid - 1, optl, opt);
	dfs(s, mid + 1, r, opt, optr);
}

void solve()
{
	cin >> n >> m;
	for(int i = 1; i <= n; i ++){
		for(int j = 1; j <= n; j ++){
			int x; Read(x);
			sum[i][j] = sum[i][j - 1] + x;
		}
	}
	
	for(int i = 1; i <= n; i ++){
		for(int j = 1; j <= n; j ++){
			sum[i][j] += sum[i - 1][j];
		}
	}
	
	memset(dp, inf, sizeof(dp));
	dp[0][0] = 0;
	
	for(int i = 1; i <= m; i ++) dfs(i);
	cout << dp[m][n] << endl;
}

int main()
{
//	ios::sync_with_stdio(false);
//	cin.tie(0); //cout.tie(0);
	
	int t = 1;
	//cin >> t; 
	while(t --) solve();
	
	return 0;
}
/*
  dp[i][j] <- dp[i-1][k] + calc(k+1, j)
  
 */
```

## 决策单调性：二分队列

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

ll w(int j, int i)
{
	ll ret = 0;
	
	return ret;
}

void solve()
{
	int n; cin >> n;
	vector <int> opt(n + 1);
	vector <ll> dp(n + 1);
	
	deque <array <int, 3> > dq; //[opt, l, r]
	dq.push_back({0, 1, n});
	for(int i = 1; i <= n; i ++){
		while(dq.front()[2] < i) dq.pop_front();
		dq.front()[1] = i;
		opt[i] = dq.front()[0], dp[i] = w(opt[i], i);
		while(dq.size() && w(dq.back()[0], dq.back()[1]) >= w(i, dq.back()[1])) dq.pop_back();
		if(!dq.size()) dq.push_back({i, i + 1, n});
		else if(w(dq.back()[0], dq.back()[2]) < w(i, dq.back()[2])){
			if(dq.back()[2] < n){
				dq.push_back({i, dq.back()[2] + 1, n});
			}
		}
		else{
			auto [j, lo, hi] = dq.back();
			int mid, x = -1;
			while(lo <= hi){
				mid = lo + hi >> 1;
				if(w(j, mid) >= w(i, mid)) x = mid, hi = mid - 1;
				else lo = mid + 1;
			}
			if(x == -1) continue;
			dq.back()[2] = x - 1;
			dq.push_back({i, x, n});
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
```

## 本质不同子序列个数

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

void solve()
{
	string s; cin >> s;
	int n = s.size();
	s = " " + s;
	map <char, int> lst;
	vector <ll> dp(n + 1, 0);
	dp[0] = 1;
	for(int i = 1; i <= n; i ++){
		dp[i] = dp[i - 1] * 2;
		if(lst.count(s[i])) dp[i] -= dp[lst[s[i]] - 1];
		lst[s[i]] = i;
	}
	cout << dp[n] << endl;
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
```

# 典题集

## 单调栈求矩形个数

```cpp
#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

char mp[1005][1005];

void solve()
{
	int n, m; cin >> n >> m;
	
	for(int i = 1; i <= n; i ++){
		for(int j = 1; j <= m; j ++){
			cin >> mp[i][j];
		}
	}
	vi h(m + 2, 0);
	h[0] = h[m + 1] = -1;
	ll ans = 0;
	
	for(int i = 1; i <= n; i ++){
		for(int j = 1; j <= m; j ++){
			if(mp[i][j] == '*') h[j] = 0;
			else h[j] ++;
		}
		stack <int> stk;
		vi l(m + 1), r(m + 1);
		stk.push(0);
		for(int j = 1; j <= m; j ++){
			while(h[stk.top()] > h[j]){
				stk.pop();
			}
			l[j] = stk.top();
			stk.push(j);
		}
		while(stk.size()) stk.pop();
		stk.push(m + 1);
		for(int j = m; j >= 1; j --){
			while(h[stk.top()] >= h[j]){
				stk.pop();
			}
			r[j] = stk.top();
			stk.push(j);
		}
		
		for(int j = 1; j <= m; j ++){
			ans += 1ll * (j - l[j]) * (r[j] - j) * h[j];
		}
	}
	cout << ans << endl;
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
```

## 悬线法 dp 求最大子矩阵

```cpp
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
	int n, m; cin >> n >> m;
	vvi mp(n + 2, vi(m + 2, 2));
	for(int i = 1; i <= n; i ++){
		for(int j = 1; j <= m; j ++) cin >> mp[i][j];
	}
	vvi l(n + 2, vi(m + 2, 0)), r(n + 2, vi(m + 2, 0)), u(n + 2, vi(m + 2, 0));
	for(int i = 1; i <= n; i ++){
		for(int j = 1; j <= m; j ++){
			if(mp[i][j] != mp[i][j - 1]) l[i][j] = l[i][j - 1] + 1;
			else l[i][j] = 1;
		}
	}
	
	for(int i = 1; i <= n; i ++){
		for(int j = m; j >= 1; j --){
			if(mp[i][j] != mp[i][j + 1]) r[i][j] = r[i][j + 1] + 1;
			else r[i][j] = 1;
		}
	}
	
	int s1 = 0, s2 = 0;
	for(int i = 1; i <= n; i ++){
		for(int j = 1; j <= m; j ++){
			if(mp[i][j] != mp[i - 1][j] && i != 1){
				u[i][j] = u[i - 1][j] + 1;
				l[i][j] = min(l[i][j], l[i - 1][j]);
				r[i][j] = min(r[i][j], r[i - 1][j]);
			}
			else u[i][j] = 1;
			s1 = max(s1, u[i][j] * (l[i][j] + r[i][j] - 1));
			s2 = max(s2, min(u[i][j], l[i][j] + r[i][j] - 1) * min(u[i][j], l[i][j] + r[i][j] - 1));
//			cerr << i << ' ' << j << ':' << endl;
//			cerr << u[i][j] << ' ' << l[i][j] << ' ' << r[i][j] << endl;
		}
	}
	
	cout << s2 << endl << s1 << endl;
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
  本题要求最大 01 子矩阵
*/
```

# 一些 blog

## 对拍器

### Windows

```cpp
#include<bits/stdc++.h>
#define orz 0
#define inf 0x3f3f3f3f
#define maxn 100005

using namespace std;

int st, ed;

int main()
{
	for(int i = 1; i <= 1; i ++)
	{
		system("random.exe");
		st = clock();
		system("zj.exe"); //正解
		ed = clock();
		system("bl.exe"); //暴力
		if(!system("fc zj.out bl.out"))
			printf("AC #%d , time: %d ms\n", i, ed - st);
		else 
		{
			printf("WA , time: %d ms\n", ed - st);
			break;
		}
	}
	return orz;
}
```

### Linux

```cpp
#include<bits/stdc++.h>
#define orz 0
#define inf 0x3f3f3f3f
#define maxn 100005

using namespace std;

int st, ed;

int main()
{
	for(int i = 1; i <= 1; i ++)
	{
		system("./random");
		st = clock();
		system("./zj"); //正解
		ed = clock();
		system("./bl"); //暴力
		if(!system("diff zj.out bl.out"))
			printf("AC #%d , time: %d ms\n", i, ed - st);
		else 
		{
			printf("WA , time: %d ms\n", ed - st);
			break;
		}
	}
	return orz;
}
```

## 第二类斯特林数

表示将 n 个两两不同的元素，划分为 k 个互不区分的非空子集的方案数。

其递推式即为：
$$
{n \brace k} = {n-1 \brace k-1} + k {n-1 \brace k}
$$


第二类 Stirling 数有通项公式：
    
$$
{n \brace m}=\sum^{m}_{i=0} {{(-1)^{m-i}i^{n}} \over {i!(m-i)!}}
$$