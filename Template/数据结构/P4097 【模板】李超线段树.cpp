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
