#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>
#include<vector>

using namespace std;
using i64=long long;

constexpr int N=5e4+1;
vector<i64> a(N);
i64 len;
int n,m;
template<typename R>R re();
bool check(i64 dis){
	int rem=0;
	i64 last=0;
	for(int i=1;i<=n;++i){
		if(a[i]-last<dis)
			++rem;
		else
			last=a[i];
	}
	if(len-last<dis)
		++rem;
	return rem<=m;
}
int main(){
	len=re<i64>();
	n=re<int>(),m=re<int>();
	for(int i=1;i<=n;++i){
		a[i]=re<int>();
	}
	i64 l=1,r=len,mid;
	while(l<r){
		mid=((r-l+1)>>1)+l;
		if(check(mid))
			l=mid;
		else
			r=mid-1;
	}
	cout<<l;
	return 0;
}
template<typename R>
R re(){
	R a=0;bool f=1;
	char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())
		if(ch=='-')
			f=0;
	for(;ch>='0' && ch<='9';ch=getchar())
		a=(a<<3)+(a<<1)+(ch^48);
	return f? a:-a;
}
