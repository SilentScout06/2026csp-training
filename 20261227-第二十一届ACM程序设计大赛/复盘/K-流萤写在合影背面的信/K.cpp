#include<type_traits>
#include<algorithm>
#include<iostream>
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
int n;
int f[2];
int main(){
//	std::cin.tie(nullptr);
	std::string s;
	n=re<int>();int m=re<int>();
	std::cin>>s;
	i64 a=1,b=0;
	int d=(n+1)>>1;
	for(int i=1,op,x;i<=m;++i){
		op=re<int>();
		if(op==3){
			a=(a*i64(d))%i64(n);b=(b*i64(d))%i64(n);
		}else{
			x=re<int>();
			if(op==1){
				f[0]=(f[0]+x)%10;f[1]=(f[1]+x)%26;
			}else{
				b=(b+i64(x))%n;
			}
		}
	}
	for(int i=0;i<n;++i){
		i64 p=(a*i+b)%i64(n);
		if(s[p]>='0'&&s[p]<='9') 
			putchar((s[p]-'0'+(10-f[0]))%10+'0');
		else if(s[p]>='a'&&s[p]<='z') 
			putchar((s[p]-'a'+(26-f[1]))%26+'a');
		else if(s[p]>='A'&&s[p]<='Z') 
			putchar((s[p]-'A'+(26-f[1]))%26+'A');
	}
	return 0;
}
