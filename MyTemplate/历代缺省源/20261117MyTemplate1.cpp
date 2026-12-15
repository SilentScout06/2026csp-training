#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>

using namespace std;

#define TIME chrono::system_clock::now().time_since_epoch().count()
const char sep=' ';
template<typename R>R re();
template<typename W>void wr(W n);
template<typename W,typename... Args>
void wr(W n,Args... args);

int main(){
	mt19937 gen(TIME);
	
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
template<typename W,typename... Args>
void wr(W n,Args... args){
	wr(n);
	putchar(sep);
	wr(args...);
	return;
}
