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
