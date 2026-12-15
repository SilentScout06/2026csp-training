#include<iostream>
#include<cstdio>
#include<ctime>
#include<chrono>
#include<random>
using namespace std;
char sep=' ';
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
	static short a[50];
	if (n<0){
		n=-n;
		putchar('-');
	}
	int top=0;
	do{
		a[top++]=(n%10);
		n/=10;
	}while(n);
	while(top)
		putchar(a[--top]^48);
//	putchar(sep);
}
template<typename W,typename... Args>
void wr(W n,Args... args){
	wr(n);
	putchar(' ');
	wr(args...);
}
int main(){
		
	return 0;
}
