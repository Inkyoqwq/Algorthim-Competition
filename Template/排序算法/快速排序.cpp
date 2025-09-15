#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 100050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

int n;
int gr[maxn], le[maxn], eq[maxn], nw[maxn]; 

int randint(int l, int r)
{
	return rand() % (r - l + 1) + l;
}

void qsort(int l, int r) //¿ìÅÅ 
{
	if(l >= r) return;
	int k = randint(l, r);
	int cnt1 = 0, cnt2 = 0, cnt3 = 0;
	for(int i = l; i <= r; i ++)
	{
		if(nw[i] > nw[k]) gr[++ cnt1] = nw[i];
		else if(nw[i] == nw[k]) eq[++ cnt2] = nw[i];
		else le[++ cnt3] = nw[i];
	}
	for(int i = 1; i <= cnt3; i ++) nw[i + l - 1] = le[i];
	for(int i = 1; i <= cnt2; i ++) nw[i + cnt3 + l - 1] = eq[i];
	for(int i = 1; i <= cnt1; i ++) nw[i + cnt3 + cnt2 + l - 1] = gr[i];
	qsort(l, l + cnt3 - 1);
	qsort(l + cnt3 + cnt2, r);
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	srand(time(0));
	
	cin >> n;
	for(int i = 1; i <= n; i ++) cin >> nw[i];
	qsort(1, n);
	for(int i = 1; i <= n; i ++) cout << nw[i] << ' ';
	return 0;
}


