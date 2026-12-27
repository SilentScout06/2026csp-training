#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<vector>
#include<queue>
#include<ctime>

using namespace std;

const char sep='\n';
int re();
template<typename W>void wr(W n);
constexpr int N=1e5+1;
int main(){
	int n=re();
	vector<vector<pair<int,int> > > a(n+1);
	for(int i=1,u,v,w;i<n;++i){
		u=re();v=re();w=re();
		a[u].push_back(make_pair(v,w));
		a[v].push_back(make_pair(u,w));
	}
	vector<int> f(n+1,-1);
	queue<int> q;
	f[1]=0;
	q.push(1);
	for(int u,v,w;!q.empty();){
		u=q.front();
		q.pop();
		for(auto it=a[u].begin();it!=a[u].end();++it){
			v=it->first;
			w=it->second;		
			if(f[v]!=-1)
				continue;
			f[v]=(f[u]+w)&1;
			q.push(v);
		}
	}
	for(int i=1;i<=n;++i)
		wr(f[i]);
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
template<typename W>
void wr(W n){
	static char a[50];
	if(n<0){
		n=-n;
		putchar('-');
	}
	int top=0;
	do{
		a[top++]=(n%10)^48;
		n/=10;
	}while(n);
	while(top)
		putchar(a[--top]);
	putchar(sep);
}
// 有参考
