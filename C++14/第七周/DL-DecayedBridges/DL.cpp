#include<type_traits>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<vector>
#include<ctime>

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
		if(n<0){
			putchar('-');
			ui64 u=-(i64)n;
			do{
				a[top++]=(u%10)^48;
				u/=10;
			}while(u);
		}else{
			do{
				a[top++]=(n%10)^48;
				n/=10;
			}while(n);
		}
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

constexpr int N=1e5+5;
int a[N],b[N];
int parent[N],cmp[N],rk[N];
i64 ans[N+1];
struct pr{
	int x,y;
};
int find(int x){
	while(parent[x]!=x)
		x=parent[x];
	return x;
}
pr unite(int x,int y){
	x=find(x);y=find(y);
	if(x==y)
		return {0,0};
	if(rk[x]<rk[y])
		swap(x,y);
	int sx=cmp[x],sy=cmp[y];
	parent[y]=x;
	cmp[x]+=cmp[y];
	if(rk[x]==rk[y])
		++rk[x];
	return {sx,sy};
}
int main(){
	int n=re<int>(),m=re<int>();
	for(int i=1;i<=m;++i){
		a[i]=re<int>();b[i]=re<int>();
	}
	for(int i=1;i<=n;++i){
		parent[i]=i;
		cmp[i]=1;
		rk[i]=0;
	}
	i64 sum=1ll*n*(n-1)/2;
	for(int i=m;i>0;--i){
		ans[i]=sum;
		pr r=unite(a[i],b[i]);
		if(r.x&&r.y)
			sum-=1ll*r.x*r.y;
	}
	for(int i=1;i<=m;++i)
		wrln(ans[i]);
	return 0;
}
