#include<bits/stdc++.h>

using namespace std;

string n1, n2;

string _add(string a, string b)
{
	string ans;
	int na[1001] = {0}, nb[1001] = {0}, nc[1001] = {0};
	int lena = a.length(), lenb = b.length(); 
	for(int i = 0; i < lena; i ++)
		na[lena - i] = a[i] - '0';
	for(int i = 0; i < lenb; i ++)
		nb[lenb - i] = b[i] - '0';
	int len = max(lena, lenb);
	
	for(int i = 1; i <= len; i ++)
	{
		if(na[i] + nb[i] + nc[i] < 10) nc[i] += na[i] + nb[i];
		else 
		{
			nc[i] += na[i] + nb[i] - 10;
			nc[i + 1] ++;
		}
	}
	
	if(nc[len + 1] != 0) len ++;
	for(int i = len; i > 0; i --)
		ans += nc[i] + '0';
	
	return ans;
}

int main()
{
	cin >> n1 >> n2;
	cout << _add(n1, n2);
	return 0;
} 
