#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 1000050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

deque <int> mx, mn;

int main()
{
	int n, k; cin >> n >> k;
	vector <int> a(n + 1, 0);
	for(int i = 1; i <= n; i ++){
		cin >> a[i];
	}
	for(int i = 1; i <= n; i ++){
		while(mn.size() && a[mn.back()] > a[i]){
			mn.pop_back();
		}
		mn.push_back(i);
		if(i - mn.front() >= k){
			mn.pop_front();
		}
		if(i >= k){
			cout << a[mn.front()] << ' ';
		} 
	}
	cout << endl;
	for(int i = 1; i <= n; i ++){
		while(mx.size() && a[mx.back()] < a[i]){
			mx.pop_back();
		}
		mx.push_back(i);
		if(i - mx.front() >= k){
			mx.pop_front();
		}
		if(i >= k){
			cout << a[mx.front()] << ' ';
		} 
	}
	
	return 0;
}
/*
  单调队列。
  对于单调递增队列：扫到一个比队尾更小的数的就不断弹出队尾，直到队空或队尾更小。
  然后把该元素插入队尾。
  
  保证了队列的单调性，和队列中元素对于原数组的有序性。
  其最优解即为队首，而队尾则是最后进入的元素。
 */
