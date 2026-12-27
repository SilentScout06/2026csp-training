// DF - 开心的金明
#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
using namespace std;
constexpr int N=1e2+1,M=3e4+1;
int v[N],p[N],s[N];
int dp[M];
int main()
{
	int n,m,ans=0;cin>>n>>m;
	for(int i=1;i<=m;i++){
		cin>>v[i]>>p[i];
		s[i]=v[i]*p[i];
	}
	for(int i=1;i<=m;i++){
		for(int j=n;j>=v[i];j--){
			dp[j]=max(dp[j],dp[j-v[i]]+s[i]);
			ans=max(ans,dp[j]);
		}
	}cout<<ans;
	return 0;
}
