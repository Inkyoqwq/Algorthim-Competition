#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define endl '\n'
#define ll long long
using namespace std;

constexpr int mod = 998244353, N = 7e5 + 5, M = 2e5 + 5;

ll n, m, k;
ll a[N];
map <ll, int> root;
struct Node {
	int val = 0;
	int ls = 0, rs = 0;
} tr[N << 4];
#define val(x) tr[x].val
#define ls(x) tr[x].ls
#define rs(x) tr[x].rs

vector <int> pool; int tot = 0; //结点池

void del(int &p)
{
	if(!p) return;
	pool.push_back(p);
	val(p) = ls(p) = rs(p) = 0;
	p = 0;
}

void add(int &p)
{
	if(pool.empty()) pool.push_back(++ tot);
	p = pool.back();
	pool.pop_back();
}

void pull(int &p)
{
	if(!p) return;
	val(p) = val(ls(p)) + val(rs(p));
	if(!val(p)) del(p);
}

void update(ll x, int y, int &p, ll l = 0, ll r = k - 1)
{
	if(!p) add(p);
	if(l == r){
		val(p) += y;
		return;
	}
	ll mid = l + r >> 1;
	if(x <= mid) update(x, y, ls(p), l, mid);
	else update(x, y, rs(p), mid + 1, r);
	pull(p);
}

int qsum(int p)
{
	if(!p) return 0;
	return val(p);
}

ll kth(ll x, int p, ll l = 0, ll r = k - 1)
{
	if(l == r) return l;
	ll mid = l + r >> 1;
	if(val(rs(p)) >= x) return kth(x, rs(p), mid + 1, r);
	else return kth(x - val(rs(p)), ls(p), l, mid);
}

void merge(int &p, int &q, ll l = 0, ll r = k - 1)
{
	if(!p){
		p = q;
		return;
	}
	if(!q) return;
	if(l == r){
		val(p) += val(q);
		del(q);
		return;
	}
	ll mid = l + r >> 1;
	merge(ls(p), ls(q), l, mid);
	merge(rs(p), rs(q), mid + 1, r);
	pull(p), pull(q);
	return;
}

void split(int x, int &p, int &q, ll l = 0, ll r = k - 1)
{ //将排名大等于 x 的部分 split
	if(!x) return;
	if(!p) return;
	if(!q) add(q);
	if(l == r){
		val(q) += x;
		val(p) -= x;
		if(!val(p)) del(p);
		return;
	}
	ll mid = l + r >> 1;
	if(val(rs(p)) >= x) split(x, rs(p), rs(q), mid + 1, r);
	else{
		rs(q) = rs(p);
		rs(p) = 0;
		split(x - val(rs(q)), ls(p), ls(q), l, mid);
	}
	pull(p), pull(q);
}

void solve()
{
	cin >> n >> m >> k;
	
	for(int i = 1; i <= n; i ++) cin >> a[i];
	sort(a + 1, a + n + 1);
	
	set <ll> s;
	for(int i = 1; i <= n; i ++){
		s.insert(a[i] / k);
		update(a[i] % k, 1, root[a[i] / k]);
	}
	ll cur = *s.rbegin(); s.erase(cur);
	
	for(int i = 1; i <= m; i ++){
		char op; cin >> op;
		if(op == 'A'){
			int x; cin >> x;
			int len0 = qsum(root[cur]), len1 = qsum(root[cur - 1]);
			if(x > len0 + len1) cout << a[n - x + 1] << endl;
			else if(x > len0){
				ll y = kth(x - len0, root[cur - 1]);
				cout << (cur - 1) * k + y << endl;
			}
			else{
				ll y = kth(x, root[cur]);
				cout << cur * k + y << endl;
			}
		}
		else{
			ll t; cin >> t;
			while(s.size() && (__int128)(cur - *s.rbegin()) * qsum(root[cur]) <= t){
				ll nxt = *s.rbegin();
				t -= (cur - nxt) * qsum(root[cur]);
				merge(root[nxt], root[cur]);
				cur = nxt;
				s.erase(cur);
			}
			ll b = t / qsum(root[cur]), c = t % qsum(root[cur]);
			if(b){
				merge(root[cur - b], root[cur]);
				cur -= b;
			}
			if(c){
				int tmproot = 0;
				split(c, root[cur], tmproot);
				merge(root[cur - 1], tmproot);
				s.insert(cur - 1);
			}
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
3 4 2
1 2 2
C 1
A 1
A 2
A 3
 */
