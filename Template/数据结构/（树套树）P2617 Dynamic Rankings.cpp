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
