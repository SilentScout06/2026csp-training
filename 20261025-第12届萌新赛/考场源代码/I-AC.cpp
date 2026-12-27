#include<algorithm> 
#include<iostream>
#include<cstring>
#include<cstdio>
using namespace std;
typedef long long ll;
int re(){
	int a=0;bool f=1;
	char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())
		if(ch=='-')
			f=0;
	for(;ch>='0'&&ch<='9';ch=getchar())
		a=(a<<3)+(a<<1)+(ch^48);
	return f? a:(-a);
}
const int N=1e5+1;
int p[N],a[N];
bool id[N],top=1;
int main(){
	int n=re();
	ll ans=0ll;
	for(int i=1;i<=n;++i){
		p[i]=re();a[i]=re();
	}
	int maxn=p[1];id[1]=1;
	for(int i=2;i<=n;++i){
		if(maxn>p[i]){
			id[i]=1;
			maxn=p[i];
		}
	}
	ll cnt=0ll;
	for(int i=1,k;i<=n;++i){
		cnt=0ll;
		if(id[i]==1){
			cnt+=1ll*a[i];
			k=i+1;
			while(k<=n&&!id[k]){
				cnt+=1ll*a[k];
				++k;
			}
			--k;
		}
		ans+=1ll*cnt*p[i];
		i=k;
	}
	cout<<ans;
	return 0;
}