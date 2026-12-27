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
constexpr int N=1e5+2;
constexpr i64 M=1e9+7;
int l[N],r[N];
i64 dp[N],sum[N];
int main(){
	int t=re<int>(),k=re<int>(),maxn=-M;
	for(int i=1;i<=t;++i){
		l[i]=re<int>();
		r[i]=re<int>();
		maxn=std::max(maxn,r[i]);
	}
	dp[0]=1ll;
	for(int i=1;i<=maxn;++i){
		dp[i]=(i64)dp[i-1];
		if(i>=k){
			dp[i]=((i64)dp[i]+(i64)dp[i-k])%M;
		}
		sum[i]=((i64)sum[i-1]+(i64)dp[i])%M;
	}
	for(int i=1;i<=t;++i){
		wrln(((i64)sum[r[i]]-(i64)sum[l[i]-1]+M)%M);
	}
	return 0;
}
