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

