#include<type_traits>
#include<algorithm>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<queue>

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
using pii=std::pair<i64,int>;
using ppii=std::priority_queue<pii,
	std::vector<pii>,std::greater<pii> >;
// 默认定义了最大堆,但greater为小根堆
#define mk std::make_pair
constexpr int N=2e5+2;
ppii q;
int main(){
	int n=re<int>(),k=re<int>();
	for(int i=1;i<=k;++i)
		q.push(mk(0,i)); // K 个窗口开始都没人
	
	i64 cnt=0,sumw=0,late=0;// 成功人数 / 总等待 / 最晚时刻
	i64 f=0,id=0,s=0,wait=0;// f 最小的窗口
	for(int i=1,t,d,w;i<=n;++i){
		t=re<int>();d=re<int>();w=re<int>();
		
		f=q.top().first;id=q.top().second;
//			选当前空闲时刻 f 最小的窗口，f 相同选编号小的
		
		s=std::max(i64(t),f);// 取堆顶算一下
		wait=s-i64(t);
		if(wait>w) // 放弃
			continue;// 不占窗口
		q.pop(); // 打完饭
		++cnt;
		sumw+=wait;
		late=std::max(late,s+d);
		q.push(mk(s+d,id));
	}
	wr(cnt,sumw,late);
	return 0;
}
