#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
#define maxn 100050
#define maxm 500050 
#define endl '\n'
#define ll long long
using namespace std;

int n;

template <typename T, int maxx> class SmallRootHeap //ÊÖ´êÐ¡¸ù¶Ñ ^^ 
{
	private:
		T heap[maxx];
		int len;
		void maintain(int x)
		{
			int y = x;
			if((x << 1) <= len && heap[y] > heap[x << 1]) y = x << 1;
			if((x << 1 | 1) <= len && heap[y] > heap[x << 1 | 1]) y = x << 1 | 1;
			if(x != y) swap(heap[x], heap[y]), maintain(y);
		}
	public:
		void push(T elem)
		{
			heap[++ len] = elem;
			for(int i = len; i != 1 && heap[i >> 1] > heap[i]; i >>= 1) 
				swap(heap[i >> 1], heap[i]);
		}
		bool empty() {return !len;}
		void pop()
		{
			if(empty()) return;
			swap(heap[1], heap[len]); -- len;
			maintain(1);
		}
		T& top() {return heap[1];}
};

SmallRootHeap <int, maxn> h;

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	
	cin >> n;
	for(int i = 1; i <= n; i ++)
	{
		int x; cin >> x;
		h.push(x);
	}
	for(int i = 1; i <= n; i ++) 
	{
		cout << h.top() << ' ';
		h.pop();
	}
	return 0;
}


