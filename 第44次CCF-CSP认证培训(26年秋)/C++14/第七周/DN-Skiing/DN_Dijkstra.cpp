#include<type_traits>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<vector>
#include<queue>

using i64=long long;
using ui64=unsigned long long;
#define mk make_pair

namespace FastIO{
	const char sep=' ';
	template<typename R>
	typename std::enable_if<std::is_integral<R>::value, R>::type
	re(){
		R a=0;bool f=1;
		int ch=getchar();
		for(;(ch!='-')&&(ch<'0'||ch>'9');ch=getchar());
		if(ch=='-'){
			f=0;
			ch=getchar();
		}
		for(;ch>='0'&&ch<='9';ch=getchar())
			a=(a<<3)+(a<<1)+(ch^48);
		return f? a:-a;
	}
	template<typename W>
	typename std::enable_if<std::is_integral<W>::value>::type
	wr(W n){
		char a[50];
		int top=0;
		ui64 u;
		if(n<0){
			putchar('-');
			u=-(i64)n;
		}else{
			u=(i64)n;
		}
		do{
			a[top++]=(u%10)^48;
			u/=10;
		}while(u);
		while(top)
			putchar(a[--top]);
	}
	inline void wr(const char* s){
		while(*s)
			putchar(*s++);
	}
	inline void wr(const std::string& s){
		wr(s.c_str());
	}
	inline void wrln(){
		putchar('\n');
	}
	inline void wr(char c){
		putchar(c);
	}
	template<typename W>
	void wrln(W n){
		wr(n);
		putchar('\n');
	}
	template<typename W,typename... Args>
	void wr(W n,Args... args){
		wr(n);
		putchar(sep);
		wr(args...);
	}
	template<typename W,typename... Args>
	void wrln(W n,Args... args){
		wr(n,args...);
		putchar('\n');
	}
}
using namespace FastIO;
using namespace std;
using pii=pair<int,int>;
constexpr int N=2e5+1,MINN=-99999999;
int H[N];
bool f[N];
int main(){
	int n=re<int>(),m=re<int>();
	vector<vector<pair<int,int> > > a(n+1);
	for(int i=1;i<=n;++i){
		H[i]=re<int>();
	}
	for(int i=1,u,v,uv,vu;i<=m;++i){
		u=re<int>();v=re<int>();
		if(H[u]>H[v]){
			uv=H[u]-H[v];
			vu=2*(H[v]-H[u]);
		}else{
			vu=H[v]-H[u];
			uv=2*(H[u]-H[v]);
		}
		a[u].push_back(mk(v,uv));
		a[v].push_back(mk(u,vu));
	}
	auto Dijkstra=[&](){
		vector<i64> dis(n+1,MINN);
		priority_queue<pii,vector<pii>,less<pii> > q;
		q.push(mk(0,1));dis[1]=0;
		
		for(int d,u,v,w;!q.empty();){
			pii t=q.top();
			d=t.first,u=t.second;
			q.pop();
			if(dis[u]!=d) continue;
			for(int i=0;i<(int)a[u].size();++i){
				v=a[u][i].first,w=a[u][i].second;
				if(dis[v]<dis[u]+w){
					dis[v]=1ll*dis[u]+1ll*w;
					q.push(mk(-dis[v],v));
				}
			}
		}
		
		i64 ans=0;
		for(int i=1;i<=n;++i)
			ans=max(ans,dis[i]);
		wr(ans);
	};		
	Dijkstra();
	return 0;
}
