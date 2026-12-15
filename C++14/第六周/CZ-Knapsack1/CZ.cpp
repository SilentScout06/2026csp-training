#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>

using namespace std;
using i64=long long;
constexpr int N=1e2+1,M=1e5+1;
int w[N],c[N];
i64 f[M];
template<typename R>R re();
template<typename W>void wr(W n);
int main(){
	int n=re<int>(),V=re<int>();
	for(int i=1;i<=n;++i)
		w[i]=re<int>(),c[i]=re<int>();
	for(int i=1;i<=n;++i){
		for(int j=V;j>=w[i];--j){
			f[j]=max(f[j],f[j-w[i]]+1ll*c[i]);
		}
	}
	wr(f[V]);
	return 0;
}
template<typename R>
R re(){
	R a=0;bool f=1;
	char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())
		if(ch=='-')
			f=0;
	for(;ch>='0' && ch<='9';ch=getchar())
		a=(a<<3)+(a<<1)+(ch^48);
	return f? a:-a;
}
template<typename W>
void wr(W n){
	static char a[50];
	if(n<0){
		n=-n;
		putchar('-');
	}
	int top=0;
	do{
		a[top++]=(n%10)^48;
		n/=10;
	}while(n);
	while(top)
		putchar(a[--top]);
//	putchar(sep);
}
