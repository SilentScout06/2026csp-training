// 重写至B-wrong75 (自作聪明版)
#include<type_traits>
#include<algorithm>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>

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
constexpr int N=1e6;
int top1,top2;
int a[N],b[N];
void init(){
	for(int i=1;7*i<=N;++i)
		a[++top1]=7*i;
	for(int i=1;6*i<=N;++i)
		b[++top2]=6*i;
}
bool bfind(int x){
	int l=0,r=top2,mid;
	while(l<r){
		mid=((r-l)>>1)+l;
		if(b[mid]<x)
			l=mid+1;
		else if(b[mid]>x)
			r=mid;
		else
			return 1;
	}
	return b[l]==x;
}
int main(){
	init();
	int n=re<int>(),ans=0;
	for(int i=0;a[i]<=n&&i<=top1;++i){
		if(bfind(n-a[i])){
//			wrln(a[i],n-a[i]);
			++ans;
		}
	}
	wr(ans? ans:-1);	
	return 0;
}
