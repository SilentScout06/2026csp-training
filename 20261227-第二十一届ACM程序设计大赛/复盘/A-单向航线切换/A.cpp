#include<type_traits>
#include<algorithm>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<vector>
#include<queue>

using i64=long long;
using ui64=unsigned long long;
#define NOW_TIME std::chrono::system_clock::now().time_since_epoch().count()

namespace FastIO{
	const char sep=' ';
	template<typename R>
	typename std::enable_if<std::is_integral<R>::value, R>::type
	re(){
		R a=0;bool neg=0;
		int ch=getchar();
		for(;(ch!='-')&&(ch<'0'||ch>'9');ch=getchar());
		if(ch=='-'){
			neg=1;
			ch=getchar();
		}
		for(;ch>='0'&&ch<='9';ch=getchar())
			a=(a<<3)+(a<<1)+(ch^48);
		return neg? (-a):a;
	}
	template<typename W>
	typename std::enable_if<std::is_integral<W>::value>::type
	wr(W n){
		ui64 u=n<0? (putchar('-'),(ui64)(-n)):(ui64)n;
		char a[50];
		int top=0;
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
using pii=std::pair<int,i64>;
using vpii=std::vector<pii>;
//using ppii=std::pair<pii,int>;
#define mk std::make_pair
constexpr int N=2e5+1;
constexpr i64 INF=4611686018427387904ll;
constexpr int MINN=2147483647;
i64 dis[N*2];
bool f[N*2];
int main(){
	int n=re<int>(),m=re<int>();
	i64 x=re<int>();
	std::vector<vpii> mp(2*n+1);
	for(int i=1,u,v;i<=m;++i){ // u,v对同维度彼此连接
		u=re<int>();v=re<int>();
		mp[u].push_back(mk(v,1ll));
		mp[v+n].push_back(mk(u+n,1ll));
	}
	for(int i=1;i<=n;++i){ // 对异维度的自己节点连接
		mp[i].push_back(mk(i+n,x));
		mp[i+n].push_back(mk(i,x));
	}
	/*
	for(int i=1;i<=n*2;++i){
		wr(i,": ");
		for(auto it=mp[i].begin();it!=mp[i].end();++it)
			wr("(",it->first,",",it->second,")"," , ");
		wrln();
	}
	*/
	auto dijkstra=[&](int st){
		for(int i=1;i<=n*2;++i){
			dis[i]=INF;
			f[i]=0;
		}
		dis[st]=0;
		std::priority_queue<pii,vpii,std::greater<pii> > q;
		q.push(mk(st,0));
		for(int d,u,v,w;!q.empty();){
			u=q.top().first;
			d=q.top().second;
			q.pop();
			if(f[u]||d>dis[u])
				continue;
			for(auto it=mp[u].begin();it!=mp[u].end();++it){
				v=it->first;w=it->second;
				if(f[v])
					continue;
				if(dis[v]>dis[u]+i64(w)){
					dis[v]=dis[u]+i64(w);
					q.push(mk(v,dis[v]));
				}
			}
		}
	};
	dijkstra(1);
	wr(std::min(dis[n],dis[n+n]));
	return 0;
}
