#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 1005
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

int mat[maxn][maxn], rowmx[maxn][maxn], rowmn[maxn][maxn], colmx[maxn][maxn], colmn[maxn][maxn];

void solve()
{
	int a, b, n; cin >> a >> b >> n;
	for(int i = 1; i <= a; i ++){
		deque <int> mx, mn;
		for(int j = 1; j <= b; j ++){
			cin >> mat[i][j];
			
			while(mx.size() && mat[i][mx.back()] < mat[i][j]) mx.pop_back();
			if(mx.size() && mx.front() + n <= j) mx.pop_front();
			mx.push_back(j);
			
			while(mn.size() && mat[i][mn.back()] > mat[i][j]) mn.pop_back();
			if(mn.size() && mn.front() + n <= j) mn.pop_front();
			mn.push_back(j);
			
			if(j >= n){
				rowmx[i][j - n + 1] = mat[i][mx.front()];
				rowmn[i][j - n + 1] = mat[i][mn.front()];
			}
		}
	}
	
	for(int j = 1; j <= b - n + 1; j ++){
		deque <int> mx, mn;
		for(int i = 1; i <= a; i ++){
			while(mx.size() && rowmx[mx.back()][j] < rowmx[i][j]) mx.pop_back();
			if(mx.size() && mx.front() + n <= i) mx.pop_front();
			mx.push_back(i);
			
			while(mn.size() && rowmn[mn.back()][j] > rowmn[i][j]) mn.pop_back();
			if(mn.size() && mn.front() + n <= i) mn.pop_front();
			mn.push_back(i);
			
			if(i >= n){
				colmx[i - n + 1][j] = rowmx[mx.front()][j];
				colmn[i - n + 1][j] = rowmn[mn.front()][j];
			}
		}
	}
	int ans = inf;
	for(int i = 1; i <= a - n + 1; i ++){
		for(int j = 1; j <= b - n + 1; j ++){
			ans = min(colmx[i][j] - colmn[i][j], ans);
		}
	}
	cout << ans;
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	int t = 1;
	//cin >> t; 
	while(t --) solve();
	
	return 0;
}
