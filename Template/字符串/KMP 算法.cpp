#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); //cout.tie(0);
	int n, m;
	string p, s;
	cin >> n >> m >> p >> s;
	p = " " + p, s = " " + s;
	vi ne(n + 1, 0);
	for(int i = 2, j = 0; i <= n; i ++){
		while(j && p[i] != p[j + 1]) j = ne[j];
		if(p[i] == p[j + 1]) j ++;
		ne[i] = j;
	}
	for(int i = 1, j = 0; i <= m; i ++){
		while(j && s[i] != p[j + 1]) j = ne[j];
		if(s[i] == p[j + 1]) j ++;
		if(j == n){
			cout << i - n << ' ';
			j = ne[j];
		}
	}
	
	return 0;
}
/*
  KMP 详解好文：https://zhuanlan.zhihu.com/p/576363046
 */
