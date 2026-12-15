#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>

using namespace std;

const int N=1e2+1;
const int M=1e3+1;
int w[N],c[N],f[M];
int re();
int main(){
	int T=re(),n=re();
	for(int i=1;i<=n;++i){
		w[i]=re();c[i]=re();
	}
	for(int i=1;i<=n;++i){
		for(int j=T;j>=w[i];--j)
			f[j]=max(f[j],f[j-w[i]]+c[i]);
	}
	cout<<f[T];
	return 0;
}
int re(){
	int a=0;bool f=1;
	char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())
		if(ch=='-')
			f=0;
	for(;ch>='0' && ch<='9';ch=getchar())
		a=(a<<3)+(a<<1)+(ch^48);
	return f? a:-a;
}
