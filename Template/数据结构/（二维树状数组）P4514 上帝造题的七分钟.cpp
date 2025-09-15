#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 2500

using namespace std;

int n, m, q;
int t1[maxn][maxn], t2[maxn][maxn], t3[maxn][maxn], t4[maxn][maxn];

int lowbit(int x)
{
	return x & -x;
}

void add(int x, int y, int k)
{
	for(int i = x; i <= n; i += lowbit(i))
		for(int j = y; j <= m; j += lowbit(j))
	{
		t1[i][j] += k;
		t2[i][j] += k * x;
		t3[i][j] += k * y;
		t4[i][j] += k * x * y;
	}
}
void range_add(int xa, int ya, int xb, int yb, int k)
{
	add(xa, ya, k);
	add(xa, yb + 1, -k);
	add(xb + 1, ya, -k);
	add(xb + 1, yb + 1, k);
}
int query(int x, int y)
{
	int res = 0;
	for(int i = x; i; i -= lowbit(i))
		for(int j = y; j; j -= lowbit(j))
			res += (x + 1) * (y + 1) * t1[i][j]
			- (y + 1) * t2[i][j]
			- (x + 1) * t3[i][j]
			+ t4[i][j];
	return res;
}
int range_ask(int xa, int ya, int xb, int yb)
{
	return query(xb, yb) - query(xb, ya - 1) - query(xa - 1, yb) + query(xa - 1, ya - 1);
}
int main()
{
	char c;
	scanf("%c%d%d", &c, &n, &m);
	while(cin >> c)
	{
		int xa, ya, xb, yb, k;
		scanf("%d%d%d%d", &xa, &ya, &xb, &yb);
		if(c == 'L')
		{
			scanf("%d", &k);
			range_add(xa, ya, xb, yb, k);
		}
		else
			printf("%d\n", range_ask(xa, ya, xb, yb));
	}
	return 0;
}
