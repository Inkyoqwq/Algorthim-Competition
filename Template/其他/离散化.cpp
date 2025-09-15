#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

int n, a[maxn], fa[maxn];
map <int, int> mp;

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n;
	for(int i = 1; i <= n; i ++)
	{
		cin >> a[i];
		fa[i] = a[i];
	}
	sort(fa + 1, fa + 1 + n); 
	int cnt = 0;
	for(int i = 1; i <= n; i ++)
		if(!mp.count(fa[i])) mp[fa[i]] = ++ cnt;
	for(int i = 1; i <= n; i ++)
		cout << mp[a[i]] << ' ';
	
	return 0;
}
//关心大小关系的离散化方式，不关心大小有更简单的写法。 

