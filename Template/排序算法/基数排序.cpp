#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define vi vector <int>
#define vvi vector <vi>
#define endl '\n'
#define ll long long
using namespace std;

inline void radix_sort(unsigned A[], int len)
{
	unsigned *B = new unsigned[len];
	int r = 65535, L[r + 1] = {0}, H[r + 1] = {0};
	for(int i = 0; i < len; ++ i)
		L[A[i] & r]++, H[(A[i] >> 16) & r]++; // 计数
	for(int i = 1; i <= r; ++ i)
		L[i] += L[i - 1], H[i] += H[i - 1]; // 求前缀和
	for(int i = len - 1; i >= 0; -- i)
		B[-- L[A[i] & r]] = A[i]; // 对低位进行计数排序
	for(int i = len - 1; i >= 0; -- i)
		A[-- H[(B[i] >> 16) & r]] = B[i]; // 对高位进行计数排序
	free(B);
}

void solve()
{
	int n; cin >> n;
	unsigned *A = new unsigned[n];
	for(int i = 0; i < n; i ++) cin >> A[i];
	radix_sort(A, n);
	for(int i = 0; i < n; i ++) cout << A[i] << ' ';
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
