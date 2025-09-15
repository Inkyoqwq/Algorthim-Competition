#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 100050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

int n;
int a[maxn], b[maxn]; 

void mergesort(int l, int r)
{
	if(l >= r) return;
	int mid = (l + r) >> 1;
	mergesort(l, mid); mergesort(mid + 1, r);
	int cnta = l, cntb = mid + 1;
	for(int i = l; i <= r; i ++)
	{
		if(cnta > mid) b[i] = a[cntb ++];
		else if(cntb > r) b[i] = a[cnta ++];
		else if(a[cnta] > a[cntb]) b[i] = a[cntb ++];
		else if(a[cnta] <= a[cntb]) b[i] = a[cnta ++];
	}
	for(int i = l; i <= r; i ++) a[i] = b[i];
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n;
	for(int i = 1; i <= n; i ++) cin >> a[i];
	mergesort(1, n);
	for(int i = 1; i <= n; i ++) cout << a[i] << ' ';
	return 0;
}


