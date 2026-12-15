#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>

using namespace std;
using i64=long long;

constexpr int N=1e3+2,M=1e4+2;
int a[N],b[N],dp[M];
int re();
int main(){
	int H=re(),n=re();
	for(int i=1;i<=n;++i){
		a[i]=re();b[i]=re();
	}
	memset(dp,0x3f,sizeof(dp));
	dp[0]=0;
	for(int i=1;i<=n;++i){
		for(int j=0;j<=H;++j){
			if(dp[j]==dp[M-1])
				continue;
			if(j+a[i]>=H){
				dp[H]=min(dp[H],dp[j]+b[i]);
			}else{
				dp[j+a[i]]=min(dp[j+a[i]],dp[j]+b[i]);
			}
		}
	}
	cout<<dp[H];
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
