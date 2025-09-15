#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 500050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

int n;
ll k;
const int mod = 1e9 + 7;

class Matrix
{
public:
	int row, col;
	ll **a;
	Matrix operator * (const Matrix& b){
		Matrix c; 
		c.init(row, b.col);
		for(int i = 1; i <= row; i ++){
			for(int j = 1; j <= b.col; j ++){
				for(int k = 1; k <= col; k ++){
					c.a[i][j] = (c.a[i][j] + a[i][k] * b.a[k][j]) % mod;
				}	
			}
		}
		return c;
	}
	void init(int r, int c){
		row = r, col = c;
		a = (ll**)malloc(sizeof(ll*) * (row + 1));
		for(int i = 1; i <= row; i ++) a[i] = (ll*)malloc(sizeof(ll) * (col + 1));
		for(int i = 1; i <= row; i ++){
			for(int j = 1; j <= col; j ++){
				a[i][j] = 0;
			}
		}
	}
	void init1(){
		if(col != row){
			cout << "Warning: Matrix with unequal numbers of rows and columns, rows: " << row << ", columns: " << col << endl;
		}
		for(int i = 1; i <= min(row, col); i ++) a[i][i] = 1;
	}
	void read(){
		for(int i = 1; i <= row; i ++){
			for(int j = 1; j <= col; j ++){
				cin >> a[i][j];
			}
		}
	}
	void print(){
		for(int i = 1; i <= row; i ++){
			for(int j = 1; j <= col; j ++){
				cout << a[i][j] << " \n"[j == col];
			}
		}
	}
};

Matrix qpow(Matrix b, ll p){
	Matrix res; res.init(b.row, b.col);
	res.init1();
	while(p){
		if(p & 1) res = res * b;
		p >>= 1;
		b = b * b;
	}
	return res;
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n >> k;
	Matrix m, ans;
	m.init(n, n); ans.init(n, n);
	m.read();
	
	ans = qpow(m, k);
	ans.print();
	return 0;
}


