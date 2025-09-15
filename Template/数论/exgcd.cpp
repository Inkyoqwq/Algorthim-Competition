#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

int a, b, x, y; 

void exgcd(int a, int b, int &x, int &y) //简写 
{
	if(b == 0) x = 1, y = 0;
	else exgcd(b, a % b, y, x), y -= a / b * x;
} 

void _exgcd(int &x, int &y, int a, int b)  
{
    if(b == 0)
    {
        x = 1, y = 0;
        return;
    }
    _exgcd(x, y, b, a % b);
    int t = x;
    x = y;
    y = t - a / b * y;
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> a >> b;
	exgcd(a, b, x, y);
	cout << x << ' ' << y;
	
	return 0;
}
/*
exgcd，扩展欧几里得，用来求形如 ax + by = gcd(a, b) 的方程的一组数解 

推论过程如下： 
-1. b = 0，gcd(a, b) = a，此时 x = 1, y = 0;
-2. b != 0，考虑到 gcd(a, b) = gcd(b, a % b)，可以先求 bx + (a % b)y = gcd(b, a % b) 再代回去。

ax + by = gcd(a, b) = gcd(b, a % b) = bx0 + (a % b)y0
由 a % b = a - (a / b) * b 
ax + by = bx0 + (a % b)y0 = bx0 + (a - a / b * b)y0 = bx0 + ay0 - (a / b)by0 = ay0 + b(x0 - (a / b)y0)
故 x = y0, y = (x0 - (a / b)y0) 

代码用递归解决即可 

参考：https://www.cnblogs.com/juruo-zzt/p/exgcd.html
*/
