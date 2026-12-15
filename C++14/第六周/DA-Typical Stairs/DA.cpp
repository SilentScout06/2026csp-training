#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>

using namespace std;
using i64=long long;
constexpr int N=1e5+1;
constexpr i64 M=1000000007;
int a[N];
bool f[N];
i64 dp[N];
int re();
int main(){
	int n=re(),m=re();
	for(int i=1;i<=m;++i){
		a[i]=re();
		f[a[i]]=1;
	}
	dp[0]=1;
	for(int i=1;i<=n;++i){
		if(f[i]){
			dp[i]=0;
		}else{
			dp[i]=dp[i-1];
			if(i>=2){
				dp[i]=(dp[i]+dp[i-2])%M;
			}
		}
	}
	cout<<dp[n];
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
