#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 105
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

const double eps = 1e-6;
int n;
double l, r;
double mi[15];

double f(double x)
{
	double sum = 0;
	for(int i = 0; i <= n; i ++)
		sum += mi[i] * pow(x, i);
	return sum;
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> l >> r;
	for(int i = n; i >= 0; i --) cin >> mi[i];
	
	while(r - l > eps)
	{
		double ml = l + (r - l) / 3, mr = r - (r - l) / 3;
		if(f(ml) > f(mr)) r = mr;
		else l = ml;
	}
	cout << fixed << setprecision(5) << l;
	
	return 0;
}

