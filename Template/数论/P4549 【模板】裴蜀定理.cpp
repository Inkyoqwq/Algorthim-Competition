#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

int n;
 
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n;
	int lst; cin >> lst;
	for(int i = 2; i <= n; i ++)
	{
		int x; cin >> x;
		lst = __gcd(lst, x);
	}
	cout << abs(lst);
	
	return 0;
}
/*
裴蜀定理：
对于二元一次不定方程 ax + by = c
其有解的条件为 gcd(a, b) | c 

其对多元一次不定方程也适用 
*/
