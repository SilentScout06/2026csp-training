#include<type_traits>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>

using namespace std;
using i64=long long;
using ui64=unsigned long long;
#define NOW_TIME chrono::system_clock::now().time_since_epoch().count()

namespace FastIO{
	const char sep=' ';
	template<typename R>
	typename enable_if<is_integral<R>::value, R>::type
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
	double re_double(){
		double x=0,y=0.1;
		bool f=1;
		int ch=getchar();
		for(;ch!='-'&&ch!='.'&&(ch<'0'||ch>'9');ch=getchar());
		if(ch=='-'){
			f=0;
			ch=getchar();
		}
		for(;ch>='0'&&ch<='9'&&ch!='.';ch=getchar())
			x=x*10+(ch^48);
		if(ch=='.'){
			ch=getchar();
			for(;ch>='0'&&ch<='9';ch=getchar())
				x+=(ch^48)*y,y*=0.1;
		}
		return f? x:-x;
	}
	template<typename W>
	typename enable_if<is_integral<W>::value>::type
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
	void wr_double(double x,int prec=6){
		if(x<0){
			putchar('-');
			x=-x;
		}
		i64 i=i64(x);
		wr(i);putchar('.');
		x-=i;
		for(int k=0,c;k<prec;++k){
			x*=10;
			c=int(x)%10;
			x-=c;
			putchar(c^48);
		}
	}
	inline void wr(const char* s){
		while(*s)
			putchar(*s++);
	}
	inline void wr(const string& s){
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
int main(){
	
	return 0;
}
