#include<type_traits>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>


using i64=long long;
using ui64=unsigned long long;
using namespace std;
constexpr int N=5e3+1;
int x[N],bonus[N];
i64 dp[N],dp_new[N];
int main(){
	ios::sync_with_stdio(0);
	cin.tie(nullptr);cout.tie(nullptr);
	int n,m;cin>>n>>m;
	for(int i=1;i<=n;++i){
		cin>>x[i];
	}
	for(int i=1,c,y;i<=m;++i){
		cin>>c>>y;
		bonus[c]=y;
	}
	i64 dp_m=0ll,dpi=0ll;
	for(int i=1;i<=n;++i){
		for(int k=1;k<=i;++i){
			dpi+=bonus[k];
			
		}
		dp[i]=max(dp[i-1],dpi);
	}
	cout<<dp_m;
	return 0;
}
