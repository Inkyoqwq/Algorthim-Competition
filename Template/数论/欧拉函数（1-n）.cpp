#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 10000050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

bool numlist[maxn];
int pri[maxn], phi[maxn], cnt;

void init(int n)
{
	phi[1] = numlist[1] = 1;
	for(int i = 2; i <= n; i ++){
		if(!numlist[i]) pri[++ cnt] = i, phi[i] = i - 1;
		for(int j = 1; j <= cnt && i * pri[j] <= n; j ++){
			numlist[i * pri[j]] = true;
			if(i % pri[j] == 0){
				phi[i * pri[j]] = phi[i] * pri[j]; //性质2
				break;
			}
			else phi[i * pri[j]] = phi[i] * phi[pri[j]]; //性质3
		}
	}
}

void solve()
{
	int n; cin >> n;
	init(n);
	for(int i = 1; i <= n; i ++) cout << phi[i] << endl;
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
  欧拉函数三个性质：
  1. 若 p 为质数，phi[p] = p^{n-1} (p - 1)
  2. 若 a | x，则 phi[ax] = a * phi[x]
  3. 若 a, b 互质，则 phi[ab] = phi[a] * phi[b]
  结合线性筛，可使求 phi[1...n] 复杂度降至 O(n)
  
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
 */
