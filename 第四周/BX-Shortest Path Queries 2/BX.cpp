#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<vector>
#include<ctime>

using namespace std;
using i64=long long;
constexpr int N=402;
i64 dis[N][N],w;
template<typename R>R re();
int main(){
	memset(dis,0x3f,sizeof(dis));
	const i64 INF=dis[0][0];
	int n=re<int>(),m=re<int>();
	for(int i=1;i<=n;++i)
		dis[i][i]=0;
	for(int i=1,u,v;i<=m;++i){
		u=re<int>();v=re<int>();
		w=re<i64>();
		dis[u][v]=w;
	}
	i64 ans=0ll;
	for(int k=1;k<=n;++k){
		for(int i=1;i<=n;++i){
			if(dis[i][k]==INF)
				continue;
			for(int j=1;j<=n;++j){
				if(dis[k][j]==INF) 
					continue;
				dis[i][j]=min(dis[i][j],
							  dis[i][k]+dis[k][j]);
			}
		}
		for(int i=1;i<=n;++i)
			for(int j=1;j<=n;++j)
				if(dis[i][j]!=INF)
					ans+=dis[i][j];
	}
	printf("%lld\n",ans);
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
