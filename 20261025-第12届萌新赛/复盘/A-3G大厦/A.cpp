#include<cstring>
#include<cstdio>
using i64=long long;
constexpr i64 N=1e4+2;
constexpr i64 MOD=998244353;
i64 dp[N]={1,1};
int main(){
	int n;scanf("%d",&n);
	for(int i=2;i<=n;++i){
		dp[i]=(dp[i-1]+dp[i-2])%MOD;
	}
	printf("%lld",dp[n]);
	return 0;
}
