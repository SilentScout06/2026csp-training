#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>
#include<vector>

using namespace std;
constexpr int N=1e5+1;
struct bridge{
	int l;
	int r;
}a[N];
int re();
int main(){
	int n=re(),m=re();
	for(int i=1;i<=m;++i){
		a[i].l=re();
		a[i].r=re();
	}
	sort(a+1,a+m+1,[&](const bridge& x,const bridge& y){
		if(x.r!=y.r)
			return x.r<y.r;
		return x.l>y.l; 
	});
	int ans=0,last=0;
	for(int i=1;i<=m;++i){
		if(last<a[i].l){
			last=a[i].r-1;
			++ans;
		}
	}
	cout<<ans;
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
