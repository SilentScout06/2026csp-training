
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
char mp[N*2];
int wk[N*2];
int m;
int main(){
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);std::cout.tie(nullptr);
	int T;cin>>T;
	for(int n;T;--T){
		cin>>n;
		char ch,ansk,k;
		int len;
		for(int i=1;i<=n;++i){
			cin>>ch>>len;
			if(i==1){
				ansk=k=ch;
				mp[++m]='F';
				wk[m]=len;
			}else{
				if(k=='N'){
//					if(ch=='N') mp[++m]='F',wk[m]=len;
					if(ch=='E') mp[++m]='R',wk[m]=-1;
					else if(ch=='W') mp[++m]='L',wk[m]=-1;
					mp[++m]='F',wk[m]=len;k=ch;
				}else if(k=='E'){
					if(ch=='N') mp[++m]='L',wk[m]=-1;
					if(ch=='S') mp[++m]='R',wk[m]=-1;
					mp[++m]='F',wk[m]=len;k=ch;
				}else if(k=='S'){
					if(ch=='E') mp[++m]='L',wk[m]=-1;
					if(ch=='W') mp[++m]='R',wk[m]=-1;
					mp[++m]='F',wk[m]=len;k=ch;
				}else if(k=='W'){
					if(ch=='S') mp[++m]='L',wk[m]=-1;
					if(ch=='N') mp[++m]='R',wk[m]=-1;
					mp[++m]='F',wk[m]=len;k=ch;
				}
			}
		}
		cout<<m<<" "<<ansk<<"\n";
		for(int i=1;i<=m;++i){
			if(wk[i]==-1)
				cout<<mp[i]<<"\n";
			else
				cout<<mp[i]<<" "<<wk[i]<<"\n";
		}
		m=0;
	}
	return 0;
}
