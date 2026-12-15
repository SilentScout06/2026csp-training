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
#define TIME std::chrono::system_clock::now().time_since_epoch().count()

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
namespace MyBinaryTemplate{
	int my_lower_bound(int a[],
		int bg,int ed,int target){
		int l=bg,r=ed,mid;
		while(l<r){
			mid=((r-l)>>1)+l;
			if(a[mid]<target)
				l=mid+1;
			else
				r=mid;
		}
		return l;
	}
	int my_upper_bound(int a[],
		int bg,int ed,int target){
		int l=bg,r=ed,mid;
		while(l<r){
			mid=((r-l)>>1)+l;
			if(a[mid]<=target)
				l=mid+1;
			else
				r=mid;
		}
		return l;
	}
	
}
using namespace FastIO;
using namespace MyBinaryTemplate;
constexpr int N=1e6+1;
int v[N];
int main(){
	std::mt19937 gen(TIME);
	std::uniform_int_distribution<int> d1(3,1e2);
	std::uniform_int_distribution<int> d2(0,20);
	int n=d1(gen),k=d2(gen);
	wrln(n,k);
	for(int i=0;i<n;++i)
		v[i]=d2(gen);
	std::sort(v,v+n);
	for(int i=0;i<n;++i)
		wr(v[i],",");
	wrln();
	int lb=my_lower_bound(v,0,n-1,k),
		ub=my_upper_bound(v,0,n-1,k);
	wrln(lb,ub);
	return 0;
}
