#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<cmath>
#include<ctime>

using namespace std;

constexpr int N=1e5+1;
int h[N],f[N];
int re();
int main(){
	int n=re();
	for(int i=1;i<=n;++i){
		h[i]=re();
	}
	f[2]=abs(h[2]-h[1]);
	for(int i=3;i<=n;++i){
		f[i]=min(f[i-1]+abs(h[i]-h[i-1]),
				 f[i-2]+abs(h[i]-h[i-2]));
	}
	cout<<f[n];
	return 0;
}
int re(){
	int a=0;bool f=1;
	char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())
		if(ch=='-')
			f=0;
	for(;ch>='0' && ch<='9';ch=getchar())
		a=(a<<3)+(a<<1)+(ch^48);
	return f? a:-a;
}
