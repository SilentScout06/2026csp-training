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
using pii=pair<int,int>;
#define mk make_pair
constexpr int N=1e5+1;
bool f[N][N];
vector<vector<pair<int,int> > > tr(N);
void dfs(int root,int parent){
	int l=int(tr[root].size());
	for(int i=0,son;i<l;++i){
		son=tr[root][i].first;
		if(son==parent)
			continue;
		dfs(son,root);
	}
}
int main(){
	int n=re<int>();
	vector<vector<pair<int,int> > > tr(n+1);
	for(int i=1,u,v,w;i<n;++i){
		u=re<int>(),v=re<int>();
		w=re<int>();
		tr[u].push_back(mk(v,w));
		tr[v].push_back(mk(u,w));
	}
	dfs(1,0);
	return 0;
}
