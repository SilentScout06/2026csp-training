#include<type_traits>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>

using i64=long long;
using ui64=unsigned long long;
#define NOW_TIME chrono::system_clock::now().time_since_epoch().count()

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
constexpr int N=2e5+1;
int fa[N];
int n,m;
auto ufind(int x){
	int px=x;
	while(fa[x]!=x)
		x=fa[x];
	fa[px]=x;
	return x;
}
auto unite=[](int x,int y){
	int fx=ufind(x),fy=ufind(y);
	if(fx!=fy)
		fa[fx]=fy;
};
auto work=[](){
	n=re<int>(),m=re<int>();
	for(int i=1;i<=n;++i)
		fa[i]=i;
	for(int i=1,z,x,y;i<=m;++i){
		z=re<int>();
		x=re<int>();y=re<int>();
		if(z==1){
			unite(x,y);
		}else if(z==2){
			wrln(ufind(x)==ufind(y)? 'Y':'N');
		}
	}
};
int main(){
	work();
	return 0;
}
