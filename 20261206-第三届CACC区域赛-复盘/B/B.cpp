#include<type_traits>
#include<algorithm>
#include<cstring>
#include<string>
#include<cstdio>

using i64=long long;
using ui64=unsigned long long;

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
constexpr int N=2e5+2;
constexpr int M=1e9;
int n,k;
i64 l[N],r[N],b[N];
bool check(i64 d){
	int used=0;
	long long lo=l[1],hi=r[1]; // 第1轮自由选(b[1]保证为0)
	int snapI=-1,snapUsed=0; // 快照：最近一个 b=1 的轮
	i64 nl,nr;
	for(int i=2;i<=n;++i){
		nl=std::max(l[i],lo-d);
		nr=std::min(r[i],hi+d);
		if(b[i]){
			snapI=i;
			snapUsed=used;
			// 拍快照
		}
		if(nl<=nr){ // 正常传播
			lo=nl;hi=nr;
		}else if(b[i]&&used<k){ // 卡住但本轮可校准：就地校准
			++used;
			lo=l[i];hi=r[i];
		}else if(snapI!=-1&&snapUsed+1<=k){ // 卡住且本轮不能校准：回退到最近校准点
			used=snapUsed+1; 
			lo=l[snapI];hi=r[snapI]; // 区间从校准点重置
			i=snapI; // 指针退回，下一轮循环从 snapI+1 重新走
			snapI=-1; // 这校准已用掉，快照作废
		}else
			return 0;
	}
	return 1;
}
int main(){
	i64 maxn=0;
	n=re<int>(),k=re<int>();
	for(int i=1;i<=n;++i){
		l[i]=re<i64>();
		r[i]=re<i64>();
		b[i]=re<i64>();
		maxn=std::max(maxn,r[i]);
	}
	i64 x=0,y=maxn,mid;
	while(x<y){
		mid=((y+x)>>1);
		if(check(mid))
			y=mid;
		else
			x=mid+1;
	}
	wr(x);
	return 0;
}
/*
4 1
0 0 0
10 10 1
10 10 0
20 20 1
*/
