#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>

using namespace std;

constexpr int N=1e3+1;
int s[N][N],dp[N][N];
int re();
int main(){
	int n=re();
	for(int i=1;i<=n;++i){
		for(int j=1;j<=i;++j)
			s[i][j]=re();
	}
	for(int i=n;i>0;--i){
		for(int j=1;j<=i;++j){
			dp[i][j]=s[i][j]+max(dp[i+1][j],
						 dp[i+1][j+1]);
		}
	}
	cout<<dp[1][1];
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
