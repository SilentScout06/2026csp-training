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
constexpr int N=2e5+2;
int l[N],r[N];
int cnt[N],diff[N];
int pre[N];
int main(){
	int n=re<int>(),m=re<int>();
	for(int i=1;i<=m;++i){
		l[i]=re<int>();r[i]=re<int>();
		++diff[l[i]];
		--diff[r[i]+1];
	}
	int cnt0=0;
	for(int i=1;i<=n;++i){
		cnt[i]=cnt[i-1]+diff[i];
		pre[i]+=pre[i-1]+(cnt[i]==1? 1:0);
		cnt0+=(cnt[i]==0)? 1:0;
	}
	int minn=n;
	for(int i=1;i<=m;++i){
		minn=std::min(minn,pre[r[i]]-pre[l[i]-1]);
	}
	wr(n-minn-cnt0);
	return 0;
}
