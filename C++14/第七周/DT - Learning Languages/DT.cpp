#include<type_traits>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<set>

using ui64=unsigned long long;
using namespace std;
constexpr int N=205;
int fa[N];
bool f[N];
set<int> s;
int dfind(int x){
	int px=x;
	while(fa[x]!=x)
		x=fa[x];
	fa[px]=x;
	return x;
}
void unite(int x,int y){
	fa[dfind(x)]=dfind(y);
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(nullptr);cout.tie(nullptr);
	int cnt_non=0,cnt=0;
	int n,m;cin>>n>>m;
	for(int i=1;i<=n+m+1;++i) fa[i]=i;
	for(int i=1,k,x;i<=n;++i){
		cin>>k;
		if(k==0){
			++cnt_non;
		}else{
			f[i]=1;
			while(k--){
				cin>>x;
				unite(i,n+x);
			}
		}
	}
	for(int i=1;i<=n;++i){
		if(f[i])
			s.insert(dfind(i));
	}
	cnt=int(s.size());
	if(!cnt){
		cout<<n;
	}else{
		cout<<cnt_non+(cnt-1);
	}
	return 0;
}
