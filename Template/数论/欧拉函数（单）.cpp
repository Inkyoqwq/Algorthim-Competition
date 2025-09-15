#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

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

void solve()
{
	int n; cin >> n;
	cout << phi(n);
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
  最坏可以 O(sqrt(n)) 求 phi 值
  
 */
