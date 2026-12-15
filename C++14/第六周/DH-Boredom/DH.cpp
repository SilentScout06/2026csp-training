#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>

using namespace std;
using i64=long long;
constexpr int N=1e5+2;
int cnt[N],maxn;
i64 dp[N];
int re();
int main(){
	int n=re();
	for(int i=1,a;i<=n;++i){
		a=re();
		++cnt[a];
		maxn=max(maxn,a);
	}
	for(int i=1;i<=maxn;++i){
		dp[i]=max(dp[i-1],dp[i-2]+1ll*i*1ll*cnt[i]);
	}
	cout<<dp[maxn];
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
