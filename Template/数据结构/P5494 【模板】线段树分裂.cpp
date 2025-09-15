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

int root[M], cnt;
struct Node {
	ll sum;
	int ls, rs;
} tr[M << 6]; int tot = 0; 
#define ls(p) tr[p].ls
#define rs(p) tr[p].rs
#define sum(p) tr[p].sum

void push_up(int p)
{
	sum(p) = sum(ls(p)) + sum(rs(p));
}

void update(int &p, int x, int k, int l = 1, int r = n)
{
	if(!p) p = ++ tot;
	if(l == r){
		sum(p) += k;
		return;
	}
	int mid = l + r >> 1;
	if(x <= mid) update(ls(p), x, k, l, mid);
	else update(rs(p), x, k, mid + 1, r);
	push_up(p);
}

ll qsum(int p, int ql, int qr, int l = 1, int r = n)
{
	if(!p) return 0;
	if(ql <= l && qr >= r) return sum(p);
	int mid = l + r >> 1;
	ll ret = 0;
	if(ql <= mid) ret += qsum(ls(p), ql, qr, l, mid);
	if(qr > mid) ret += qsum(rs(p), ql, qr, mid + 1, r);
	return ret;
}

int kth(int p, int k, int l = 1, int r = n)
{
	if(sum(p) < k) return -1;
	if(l == r) return l;
	int mid = l + r >> 1;
	if(sum(ls(p)) >= k) return kth(ls(p), k, l, mid);
	else return kth(rs(p), k - sum(ls(p)), mid + 1, r);
}

int merge(int &p, int &q, int l = 1, int r = n)
{
	if(!p) return q;
	if(!q) return p;
	if(l == r){
		sum(p) += sum(q);
		return p;
	}
	int mid = l + r >> 1;
	ls(p) = merge(ls(p), ls(q), l, mid);
	rs(p) = merge(rs(p), rs(q), mid + 1, r);
	push_up(p);
	return p;
}

void split(int &p, int &q, int sl, int sr, int l = 1, int r = n)
{
	if(sr < l || sl > r) return;
	if(!p) return;
	if(sl <= l && sr >= r){
		q = p;
		p = 0;
		return;
	}
	if(!q) q = ++ tot;
	int mid = l + r >> 1;
	if(sl <= mid) split(ls(p), ls(q), sl, sr, l, mid);
	if(sr > mid) split(rs(p), rs(q), sl, sr, mid + 1, r);
	push_up(p), push_up(q);
}

void solve()
{
	cin >> n >> m;
	cnt = 1;
	for(int i = 1; i <= n; i ++){
		int k; cin >> k;
		update(root[1], i, k);
	}
	while(m --){
		int op; cin >> op;
		if(op == 0){
			int p, l, r; cin >> p >> l >> r;
			++ cnt;
			split(root[p], root[cnt], l, r);
		}
		else if(op == 1){
			int p, q; cin >> p >> q;
			root[p] = merge(root[p], root[q]);
		}
		else if(op == 2){
			int p, x, k; cin >> p >> k >> x;
			update(root[p], x, k);
		}
		else if(op == 3){
			int p, l, r; cin >> p >> l >> r;
			cout << qsum(root[p], l, r) << endl;
		}
		else{
			int p, k; cin >> p >> k;
			cout << kth(root[p], k) << endl;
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
