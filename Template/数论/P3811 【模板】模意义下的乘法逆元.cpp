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

