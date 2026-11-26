#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>

using namespace std;
using i64=long long;

constexpr int N=3e3+1;
constexpr i64 Mod=998244353;
int a[N],b[N];
int re();
int main(){
	int n=re();
	for(int i=1;i<=n;++i){
		a[i]=re();b[i]=re();
	}
	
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
