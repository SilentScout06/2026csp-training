#include<type_traits>
#include<algorithm>
#include<cstring>
#include<string>
#include<cstdio>
#include<vector>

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
constexpr int N=2e5+1;
constexpr i64 MOD=998244353;
i64 fact[N*32],inv_fact[N*32];
i64 powM(i64 a,i64 b){
	i64 res=1;
	for(;b;b>>=1){
		if(b&1)
			res=res*a%MOD;
		a=a*a%MOD;
	}
	return res;
}
void calcfact(int n){
	fact[0]=1;
	for(int i=1;i<=n;++i){
		fact[i]=fact[i-1]*i%MOD;
	}
	inv_fact[n]=powM(fact[n],MOD-2);
	for(int i=n-1;i>=0;--i){
		inv_fact[i]=inv_fact[i+1]*(i+1)%MOD;
	}	
}
int a[N],c[N],f[N];
int main(){
	int n=re<int>();
	for(int i=1;i<=n;++i) a[i]=re<int>();
	std::vector<int> vals; // 所有路径值
	for(int i=1,x;i<=n;++i){
		x=a[i];
		while(x>=1)
			vals.push_back(x),x>>=1;
	}
	sort(vals.begin(),vals.end());
	int v_max=1; // 最大公共值 v_max,扫描连续相同段段长 == n 的最大值
	int mk=0,len=(int)vals.size(); // 公共链长度-1
	for(int i=0,it,run;i<len;){
		it=i;
		while(it<len-1&&vals[it]==vals[it+1]) ++it;
		run=it-i+1;i=it+1;
		if(run==n) // 升序覆盖 → 最终留下最大公共值
			v_max=vals[it];
//		wrln("->",it,i);
	}
//	wrln(v_max);
	// 每个数到 v_max 的步数
	i64 sum=0ll;
	for(int i=1;i<=n;++i){
		c[i]=0;
		while((a[i]>>c[i])>v_max) ++c[i];
		sum+=(i64)c[i];
	}
	while((v_max>>mk)>1) ++mk;
	calcfact(sum+n*mk);
	i64 ans=0ll,wi,fi;
	for(int i=0;i<=mk;++i){
		wi=fact[sum+n*i];
		for(int j=1;j<=n;++j){
			wi=wi*inv_fact[c[j]+i]%MOD;
		}
		fi=wi;
		for(int j=0,d;j<i;++j){
			d=i-j;
			fi-=f[j]*fact[n*d]%MOD*powM(inv_fact[d],n);
		}
		f[i]=(int)((fi%MOD+MOD)%MOD);
		ans+=f[i];
	}
	wr((ans%MOD+MOD)%MOD);
	return 0;
}
