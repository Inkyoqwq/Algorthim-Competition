#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define llinf 0x3f3f3f3f3f3f3f3f
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

const int mod = 998244353, N = 2e5 + 5, M = 2e5 + 5;

ll jc[N];
void init()
{
	jc[0] = jc[1] = 1;
	for(int i = 2; i <= 2e5; i ++) jc[i] = jc[i - 1] * i % mod;
}

void exgcd(ll a, ll b, ll &x, ll &y) //简写 
{
	if(b == 0) x = 1, y = 0;
	else exgcd(b, a % b, y, x), y -= a / b * x;
} 

ll inv(ll k)
{
	ll x, y; exgcd(k, mod, x, y);
	return (x % mod + mod) % mod;
}

ll C(int n, int m)
{
	if(m > n || n < 0 || m < 0) return 0;
	return jc[n] * inv(jc[m]) % mod * inv(jc[n - m]) % mod;
}

void solve()
{
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	
	init();
	
	int t = 1;
	//cin >> t; 
	while(t --) solve();
	
	return 0;
}
