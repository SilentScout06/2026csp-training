
#include<algorithm>
#include<iostream>
#include<cstring>
#include<string>
#include<cstdio>
//#include<>
using i64=long long;
using ui64=unsigned long long;

namespace FastIO{
	template<typename R>
	typename std::enable_if<std::is_integral<R>::value, R>::type
	re(){
		R a=0;bool neg=0;
		int ch=getchar();
		for(;(ch!='-')&&(ch<'0'||ch>'9');ch=getchar());
		if(ch=='-'){
			neg=1;ch=getchar();
		}
		for(;ch>='0'&&ch<='9';ch=getchar())
			a=(a<<3)+(a<<1)+(ch^48);
		return neg? (-a):a;
	}
	template<typename W>
	typename std::enable_if<std::is_integral<W>::valve>::type
	wr(W n){
		char a[50];int top=0;
		ui64 u=(n<0)? (putchar('-'),-i64(n)):(i64)n;
		do{
			a[++top]=(n%10)^48;
			u/=10;
		}while(u);
		while(top)
			putchar(a[--top]);
	}
}
using namespace FastIO;
using namespace std;
constexpr int N=1e5+2;
struct Hero{
	string id;
	int a;
	int b;
	int t;
	int sum;
	int qua;
}H[N];
int main(){
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);std::cout.tie(nullptr);
	int n,k,X,Y;
	cin>>n>>k>>X>>Y;
	for(int i=1;i<=n;++i){
		cin>>H[i].id;
		cin>>H[i].a>>H[i].b>>H[i].t;
//		H[i].a=re<int>();
//		H[i].b=re<int>();
//		H[i].t=re<int>();
		H[i].sum=H[i].a+H[i].b;
//		wr(H[i].a);wr(" ");wr(i);wrln();
//		cout<<H[i].a<<"\n";
		if((H[i].a>=X)&&(H[i].sum>=Y))
			H[i].qua=1;
		else
			H[i].qua=0;
	}
	sort(H+1,H+n+1,[&](Hero &x,Hero &y){
		if(x.qua!=y.qua){
			return x.qua>y.qua;
		}else if(x.sum!=y.sum){
			return x.sum>y.sum;
		}else if(x.b!=y.b){
			return x.b>y.b;
		}else if(x.t!=y.t){
			return x.t<y.t;
		}else{
			return x.id<y.id;
		}
	});
	bool F=0;
//	for(int i=1;i<=n;++i)
//		cout<<H[i].id<<" "<<H[i].sum<<" "<<H[i].qua<<"\n";
	for(int i=1;i<=k;++i){
		if(H[i].qua){
			cout<<H[i].id<<" "<<(H[i].sum)<<"\n";F=1;		
		}else{
			break;
		}	
	}
	if(F);
	else{
		cout<<"NONE";
	}
	return 0;
}
/*
7 3 60 120
i01 50 200 0
i02 70 40 0
i03 60 60 2
k00 60 60 2
i09 90 30 1
a01 79 100 50
a02 80 69 50

6 1 60 120
hero01 70 60 150
hero02 50 90 100
hero03 60 70 150
hero04 60 70 120
hero05 60 70 120
hero06 80 30 90

6 6 0 0
AB 1 1 1
ab 1 1 1
a2 1 1 1
j2 1 1 1
99 1 1 1
9a 1 1 1
*/
