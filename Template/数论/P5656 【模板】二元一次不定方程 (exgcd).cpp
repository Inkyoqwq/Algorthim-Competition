#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

void exgcd(ll a, ll b, ll& x, ll& y)
{
	if(b == 0) x = 1, y = 0;
	else exgcd(b, a % b, y, x), y -= a / b * x;
}

void run()
{
	ll a, b, c; cin >> a >> b >> c;
	ll gcd = __gcd(a, b);
	if(c % gcd != 0) {cout << -1 << endl; return;}
	c /= gcd, a /= gcd, b /= gcd;
	ll x, y;
	exgcd(a, b, x, y);
	x *= c, y *= c;
	ll xmin = (x % b + b) % b, ymin = (y % a + a) % a;
	if(xmin == 0) xmin += b;
	if(ymin == 0) ymin += a;
	ll xmax = x + (y - ymin) / a * b, ymax = y + (x - xmin) / b * a;
	if(xmax > 0 && ymax > 0) 
		cout << (xmax - xmin) / b + 1 << ' ' << xmin << ' ' << ymin << ' ' << xmax << ' ' << ymax;
	else cout << xmin << ' ' << ymin;
	cout << endl;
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


