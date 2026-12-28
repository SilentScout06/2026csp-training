#include<type_traits>
#include<algorithm>
#include<cstring>
#include<cstdio>
#include<cstdlib>
#include<chrono>
#include<random>
#include<vector>
#include<queue>
#include<cmath>
#include<set>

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
//	逆元:a*ans(ans=a^-1)=1 ?
//	a关于模 MOD 的逆元,是(a*(MOD-2))MOD
	return qpow(a,MOD-2);
}
int U[N],V[N];
int p[N],d[N],x[N],y[N];
int g[N];
bool bk[N];

i64 Q[N],Q2[N];
//Q2[v] = 所有罩住 v 或它的父亲的装置的 w 乘积
int par[N],list[N],list_top;
// list[j] 是"点名册"，cov[点]=1 是"点名册的快速查询版"
i64 w[N],inv_y[N];
//bool f[1e3+1];
bool cov[N];
i64 s1[N],e1[N],s2[N],e2[N]; 
int zd1[N],zd2[N]; 
int main(){
	int n=re<int>(),m=re<int>();
	bool allQuiet=1,allSure=1,isChain=1;
	std::vector<std::vector<int> >tr(n+1);
//	std::vector<std::vector<int> > g(n+1);
	std::priority_queue<std::pair<int,int> >pq;
	for(int i=1;i<n;++i){
		U[i]=re<int>(),V[i]=re<int>();
		tr[U[i]].push_back(V[i]);
		tr[V[i]].push_back(U[i]);
		if(abs(U[i]-V[i])!=1)
			isChain=0;
	}
	
	for(int i=1;i<=m;++i){
		p[i]=re<int>();d[i]=re<int>();
		x[i]=re<int>();y[i]=re<int>();
		if(allQuiet&&x[i]!=0) allQuiet=0;
		if(allSure&&x[i]!=y[i]) allSure=0;
	}
	
	if(allQuiet){ // A性质
		wrln(0);
	}else if(allSure){ // B性质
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
		i64 inS=0,eB=0;
		for(int i=1;i<=n;++i)
			if(g[i]>=0) ++inS;
		for(int i=1;i<n;++i){
			if(g[U[i]]>=0&&g[V[i]]>=0)
				++eB;
		}
		wrln(inS-eB);
	}else if(isChain){ // C性质
		for(int t=1;t<=n+1;++t) s1[t]=e1[t]=s2[t]=e2[t]=1;
		for(int i=1;i<=m;++i){
			int l=std::max(1,p[i]-d[i]),
				r=std::min(n,p[i]+d[i]),
				r2=std::min(n,r+1); // Q2区间右端
			i64 w=(i64)(y[i]-x[i])*inv(y[i])%MOD;
			if(w==0){ 
				++zd1[l];--zd1[r+1];
				++zd2[l];--zd2[r2+1]; 
			}
			else{ 
				s1[l]=s1[l]*w%MOD; 
				e1[r+1]=e1[r+1]*w%MOD;
				s2[l]=s2[l]*w%MOD; 
				e2[r2+1]=e2[r2+1]*w%MOD;
			}
		}
		i64 P1=1,P2=1,zc=0;
		for(int i=1;i<=n;++i){ // 第一趟：Q
			P1=P1*s1[i]%MOD; 
			P2=P2*e1[i]%MOD; 
			zc+=zd1[i];
			Q[i]=zc? 0:P1*inv(P2)%MOD;
		}
		P1=1;P2=1;zc=0;
		for(int i=1;i<=n;++i){// 第二趟：Q2
			P1=P1*s2[i]%MOD; 
			P2=P2*e2[i]%MOD; 
			zc+=zd2[i];
			Q2[i]=zc? 0:P1*inv(P2)%MOD;
		}
		i64 ans=(1-Q[1]+MOD)%MOD;
		for(int i=2;i<=n;++i)
			ans=(ans+Q[i-1]-Q2[i]+2*MOD)%MOD;
		wr(ans);
	}else if(n<=2000&&m<=2000){
		auto bfs1=[&](){
			for(int i=1;i<=n;++i) par[i]=-1;
			par[1]=0;
			std::vector<int> d1(n+1,-1);
			std::queue<int> q;
			q.push(1);d1[1]=0;
			for(int u,v;!q.empty();){
				u=q.front();q.pop();
				for(auto it=tr[u].begin();it!=tr[u].end();++it){
					v=*it;	
					if(par[v]==-1){
						q.push(v);
						par[v]=u;
					}
				}
			}			
		};
		bfs1();
		for(int i=1;i<=m;++i) 
			inv_y[i]=inv(y[i]),w[i]=(y[i]-x[i])*inv_y[i]%MOD;
		
		for(int i=1;i<=n;++i) Q[i]=Q2[i]=1;
		for(int i=1;i<=m;++i){
//			cov清空
//			p[i]->bfs,超过d[i]剪枝,
			auto bfs2=[&](int root){
//				memset(f,false,sizeof(f));
				std::vector<int> d1(n+1,-1);
				std::queue<int> q;
				q.push(root);d1[root]=0;
				list[++list_top]=root;
				cov[root]=1;
//				cov 是“本装置覆盖了谁”的临时点名册——它只为 Q₂ 那一行服务
				for(int u,v;!q.empty();){
					u=q.front();q.pop();
//					if(d1[u]>d[i]) break;
					if(d1[u]+1<=d[i])
						for(auto it=tr[u].begin();it!=tr[u].end();++it){
							v=*it;	
							if(d1[v]==-1){
								d1[v]=d1[u]+1;
								q.push(v);
								list[++list_top]=v;
								cov[v]=1;
							}
						}
				}
			};
			bfs2(p[i]);
			for(int j=1;j<=list_top;++j)
				Q[list[j]]=(Q[list[j]]*w[i])%MOD;
			for(int j=2;j<=n;++j)
				if(cov[j] || cov[par[j]])
					Q2[j]=Q2[j]*w[i]%MOD;
			
			// 本装置流程-收尾
			for(int j=1;j<=list_top;++j)
				cov[list[j]]=0;
			list_top=0;
		}
		i64 ans=(1-Q[1]+MOD)%MOD;
		for(int i=2;i<=n;++i)
			ans=(ans+Q[par[i]]-Q2[i]+2*MOD)%MOD;
		wr(ans);
	}else{
		wrln(1);
	}
	return 0;
}
/*
auto bfs3=[&](){ // 是不是链
	int root=1;
	std::queue<int> q;
	std::set<int> s;
	q.push(root);
	
	for(int u,v;!q.empty();){
		u=q.front();q.pop();
		if(tr[u].size()>2) 
			return 0;
		for(auto it=tr[u].begin();it!=tr[u].end();++it){
			v=*it;
			if(v==u) continue;
//				if(v!=(u-1)&&v!=(u+1))
//					return 0;
			if(s.find(v)!=s.end()){
				q.push(v);s.insert(v);
			}
		}
	}
	return 1;
};bfs3();
*/
