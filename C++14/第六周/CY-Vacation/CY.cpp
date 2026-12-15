#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>

using namespace std;

constexpr int N=1e5+1;
struct Vacation{
	int a[3];
}v[N];
int dp[N][3];
int re();
int main(){
	int n=re();
	for(int i=1;i<=n;++i){
		for(int j=0;j<3;++j)
			v[i].a[j]=re();
	}
	for(int j=0;j<3;++j)
		dp[1][j]=v[1].a[j];
	for(int i=1;i<=n;++i){
		dp[i][0]=v[i].a[0]+max(dp[i-1][1],dp[i-1][2]);
		dp[i][1]=v[i].a[1]+max(dp[i-1][0],dp[i-1][2]);
		dp[i][2]=v[i].a[2]+max(dp[i-1][0],dp[i-1][1]);
	}
	printf("%d",max({dp[n][0],dp[n][1],dp[n][2]}));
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
