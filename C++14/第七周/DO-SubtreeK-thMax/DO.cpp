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
using vi=vector<int>;
constexpr int N=1e5+1;
int val[N];
vi tr[N],ans[N];
vi merge(vi& a,vi& b){
	vi res;
	int i=0,j=0,la=int(a.size()),lb=int(b.size());
	while(i<la&&j<lb&&res.size()<20){
		if(a[i]>b[j])
			res.push_back(a[i++]);
		else
			res.push_back(b[j++]);
	}
	while(i<la&&res.size()<20) res.push_back(a[i++]);
	while(j<lb&&res.size()<20) res.push_back(b[j++]);
	return res;
}
void dfs(int root,int pr){
	vi cur;
	cur.push_back(val[root]);
	for(int i=0,son;i<(int)tr[root].size();++i){
		son=tr[root][i];
		if(son==pr)
			continue;
		dfs(son,root);
		cur=merge(cur,ans[son]);
	}
	ans[root]=cur;
}
int main(){
	int n=re<int>(),q=re<int>();
	for(int i=1;i<=n;++i){
		val[i]=re<int>();
	}
	for(int i=1,u,v;i<n;++i){
		u=re<int>(),v=re<int>();
		tr[u].push_back(v);
		tr[v].push_back(u);
	}
	dfs(1,0);
	for(int v,k;q;--q){
		v=re<int>(),k=re<int>();
		wrln(ans[v][k-1]);
	}
	return 0;
}
