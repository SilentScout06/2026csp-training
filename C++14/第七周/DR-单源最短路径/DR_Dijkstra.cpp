#include<type_traits>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<vector>
#include<queue>

using i64=long long;
using ui64=unsigned long long;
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

#define mk make_pair
using pii=pair<int,int>;
constexpr int N=1e4+1;
constexpr int INF=0x7fffffff;
constexpr int MINN=2147483647;
int dis[N];
bool f[N];
int main(){
	int n=re<int>(),m=re<int>(),s=re<int>();
	vector<vector<pii> > a(n+1);
	for(int i=0,u,v,w;i<m;++i){
		u=re<int>();v=re<int>();w=re<int>();
		a[u].push_back(mk(v,1ll*w));
	}
	auto dijkstra=[&](){
		for(int i=1;i<=n;++i){
			dis[i]=INF;
			f[i]=0;
		}
		dis[s]=0;
		priority_queue<pii,vector<pii>,greater<pii> > q;
		q.push(mk(s,0));
		for(int d,u,v,w;!q.empty();){
			u=q.top().first;
			d=q.top().second;
			q.pop();
			if(f[u]||d>dis[u])
				continue;
			for(auto it=a[u].begin();it!=a[u].end();++it){
				v=it->first,w=it->second;
				if(f[v]) continue;
				if(dis[v]>dis[u]+w){
					dis[v]=dis[u]+w;
					q.push(mk(v,dis[v]));
				}
			}
		}
	};
	dijkstra();
	for(int i=1;i<=n;++i){
		wr(dis[i]==INF? MINN:dis[i]);
		putchar(' ');
	}
	return 0;
}
