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
			neg=0;
			ch=getchar();
		}
		for(;ch>='0'&&ch<='9';ch=getchar())
			a=(a<<3)+(a<<1)+(ch^48);
		return neg? (-a):a;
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
//using namespace std;
constexpr int N=2e5+2;
int a[N];
int main(){
	int n=re<int>(),m=re<int>();
	for(int i=1;i<=n;++i){
		a[i]=re<int>();
	}
	int pg=0,tl=0,em_pg=0,it=0;
	for(int i=1;i<=n;){
		if(!it){
			it=i;
			while(a[it]==a[it+1]) ++it;
			it=it-i+1;i+=it;
//			wrln(it,i,"!");
		}
		while(it>0){
//			wr("-> ",em_pg,it+1);
			if(em_pg<=1){
				em_pg=m;
				++pg;
			}
			if(it+1<=em_pg){
				++tl;
				em_pg-=it+1;
				it=0;
			}else{
				it-=(em_pg-1);
				em_pg=0;
				++tl;
			}
//			wrln(" ",em_pg);
		}	
	}
	wr(pg,tl);
	return 0;
}
