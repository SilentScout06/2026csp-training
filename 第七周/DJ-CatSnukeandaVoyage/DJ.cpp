#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>
#include<vector>
#include<queue>

using namespace std;
using i64=long long;
constexpr int N=2e5+1;
int n,m;
int f[N];
void bfs(int s,vector<vector<int> >& a){
	for(int i=1;i<=n;++i)
		f[i]=-1;
	f[s]=0;
	queue<int> q;
	q.push(1);
	for(int u,v;!q.empty();){
		u=q.front();
		q.pop();
		for(auto it=a[u].begin();it!=a[u].end();++it){
			v=*it;
			if(f[v]>2){
				return;
			}
			if(f[v]!=-1) continue;
			f[v]=f[u]+1;
			q.push(v);
		}
	}
}
int re();
int main(){
	n=re(),m=re();
	vector<vector<int> > a(n+1,vector<int>());
	for(int i=1,u,v;i<=m;++i){
		u=re();v=re();
		a[u].push_back(v);
		a[v].push_back(u);
	}
	bfs(1,a);
	printf((f[n]<=2&&f[n]!=-1)? "POSSIBLE":"IMPOSSIBLE");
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
