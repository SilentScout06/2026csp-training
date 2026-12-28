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
using pii=std::pair<int,int>;
#define mk std::make_pair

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
		ui64 u=n<0? (putchar('-'),-(ui64)n):(ui64)n;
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
constexpr int N=1e5+2;
constexpr i64 MOD=998244353;
i64 qpow(i64 a,i64 b){
	i64 res=1ll;a%=MOD;
	for(;b;b>>=1){
		if(b&1)
			res=res*a%MOD;
		a=a*a%MOD;
	}
	return res;
}
i64 inv(long long a){
	return qpow(a,MOD-2);
}
int U[N],V[N];
int p[N],d[N],x[N],y[N];
int g[N];
bool bk[N];
int main(){
	int n=re<int>(),m=re<int>();
	std::vector<std::vector<int> >tr(n+1);
//	std::vector<std::vector<int> > g(n+1);
	std::priority_queue<std::pair<int,int> >pq;
	for(int i=1;i<n;++i){
		U[i]=re<int>(),V[i]=re<int>();
		tr[U[i]].push_back(V[i]);
		tr[V[i]].push_back(U[i]);
	}
	int F=1;
	for(int i=1;i<=m;++i){
		p[i]=re<int>();d[i]=re<int>();
		x[i]=re<int>();y[i]=re<int>();
		if(x[i]!=0) F=2;
		if(F!=1){
			if(x[i]!=y[i]) 
				F=0;
		}
	}
	if(F==1){ // A性质
		wrln(0);
	}else if(F==2){ // B性质
		for(int i=1;i<=n;++i) g[i]=-1;
		for(int i=1;i<=m;++i){
			g[p[i]]=std::max(g[p[i]],d[i]);
			pq.push(mk(d[i],p[i]));
		}
		for(int d,u,v,len;!pq.empty();){
			pii t=pq.top();pq.pop();
			d=t.first,u=t.second;
			len=(int)tr[u].size();
			if(d<g[u])
				continue;
			for(int i=0;i<len;++i){
				v=tr[u][i];
				if(d-1>g[v]){
					g[v]=d-1;
					pq.push(mk(d-1,v));
				}
			}
		}
		long long inS=0,eB=0;
		for(int i=1;i<=n;++i)
			if(g[i]>=0) ++inS;
		for(int i=1;i<n;++i){
			if(g[U[i]]>=0&&g[V[i]]>=0)
				++eB;
		}
		wrln(inS-eB);
	}else{
		wrln(1);
	}
	return 0;
}
/*
2 2
1 2
1 0 2 2
2 0 2 2


4 3
1 2
2 3
3 4
1 0 1 1
4 0 1 1
2 1 1 1
*/
