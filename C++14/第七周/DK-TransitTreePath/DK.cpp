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

#define mk make_pair
using i64=long long;
using pr=pair<int,i64>;
using vp=vector<pr>;

const char sep='\n';
template<typename R>R re();
template<typename W>void wr(W n);

int main(){
	int n=re<int>();
	vector<vp> tr(n+1,vp()); 
	vector<i64> dis(n+1,-1ll);
	for(int i=1,u,v,w;i<n;++i){
		u=re<int>();v=re<int>();w=re<int>();
		tr[u].push_back(mk(v,1ll*w));
		tr[v].push_back(mk(u,1ll*w));
	}
	int Q=re<int>(),k=re<int>();
	auto bfs=[&](){
		i64 w;
		queue<int> q;
		q.push(k);
		dis[k]=0ll;
		for(int u,v;!q.empty();){
			u=q.front();
			q.pop();
//			printf("%d: ",u);
			for(auto it=tr[u].begin();it!=tr[u].end();++it){
				v=it->first,w=1ll*it->second;
				if(dis[v]!=-1)
					continue;
				dis[v]=1ll*dis[u]+w;
				q.push(v);
//				printf("(%d, %d, %lld), ",u,v,w);
			}
//			cout<<"\n";
		}
		
	};
	bfs();
	for(int x,y;Q;--Q){
		x=re<int>(),y=re<int>();
		wr(1ll*dis[x]+1ll*dis[y]);
	}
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
