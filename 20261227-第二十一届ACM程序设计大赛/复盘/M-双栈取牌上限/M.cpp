#include<type_traits>
#include<algorithm>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<vector>
#include<map>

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
		ui64 u=n<0? (putchar('-'),(ui64)(-n)):(ui64)n;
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
constexpr int N=2e5+1;
int a[N],b[N];
int bk[N*2],bka[N*2];
int main(){
	int maxn=0;
//	std::map<int,int> bk,bka;
	std::map<int,int> bk2;
	int n=re<int>(),m=re<int>();
	for(int i=1;i<=n;++i){
		a[i]=re<int>();
	}
	for(int i=1;i<=m;++i){
		b[i]=re<int>();
		++bk[b[i]];++bk2[b[i]];
	}
	int j=m,k=-1;
	for(;j>0;--j){ // (i=0)先缩 j 直到右前缀 j 自身合法
		auto pd=[&](int k)->int{
			if(bk2[k]>3)
				return k;
			for(auto it=bk2.begin();it!=bk2.end();++it){
				if((it->second)>3)
					return it->first;
			}
			return 0;
		};
		k=pd(k);
		if(k==0)
			break;
		--bk2[b[j]];
		--bk[b[j]];
	}
	maxn=j;
//	固定 i 时存在最大的 j
	for(int i=1;i<=n;++i){
		++bk[a[i]];++bka[a[i]];
		if(bka[a[i]]>3) // 左前缀 i 自身已有某类型 > 3,缩 j 救不了它
			break;
	
		while(bk[a[i]]>3){ // 整体合法性被破坏
			--bk[b[j]];--j;
		}
		maxn=std::max(maxn,i+j);
	}
	wr(maxn);
	return 0;
}
/*
选 i = [0,n], j = [0,m],
使左前缀 i与右前缀 j 合并后,每种类型 ≤ 3 张,
最大化 i + j

全扫 map 找超限类型 -> 超时
*/
/*
auto pd=[&](int k)->int{
	if(bk[k]>3)
		return k;
	for(auto it=bk.begin();it!=bk.end();++it){
		if((it->second)>3)
			return it->first;
	}
	return 0;
};
auto pda=[&]()->bool{
	for(auto it=bka.begin();it!=bka.end();++it){
		if((it->second)>3)
			return it->first;
	}
	return 0;
};
*/
