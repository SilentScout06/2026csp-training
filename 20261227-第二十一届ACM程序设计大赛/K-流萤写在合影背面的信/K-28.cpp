#include<type_traits>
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
}
//using namespace FastIO;
using namespace std;
int n,m;
void work1(string &s,int x){
//	int len=s.length();
	for(int i=0;i<n;++i){
		if(s[i]>='0'&&s[i]<='9'){
			s[i]=(((s[i]-'0'-(x%10))+10)%10)+'0';
		}else if(s[i]>='A'&&s[i]<='Z'){
			s[i]=(((s[i]-'A'-(x%26))+26)%26)+'A';
		}else if(s[i]>='a'&&s[i]<='z'){
			s[i]=(((s[i]-'a'-(x%26))+26)%26)+'a';
		}
	}
}
void work2(string &s,int x){
	/*
	string s2=s;
	int n=s.length();
	x%=len;
	int st=x,top=0;
	for(int i=0,j=st;j<len;++i,++j){
	s2[j]=s[i];
}
	for(int i=len-1,j=st-1;j>=0;--i,--j){
	s2[j]=s[i];
}
	s=s2;
//	cout<<s2<<endl;
	*/
	string s2=s;
//	int len=s.length();
	x%=n;
	int st=x,top=0;
	for(int i=st;i<n;++i){
		s2[top++]=s[i];
	}
	for(int i=0;i<st;++i){
		s2[top++]=s[i];
	}
	s=s2;
}
void work3(string &s){
	/*
	string s2=s;
	int l=s.length(),top=0;
	for(int i=0;i<l;i+=2){
	s2[top++]=s[i];
}
	for(int i=1;i<l;i+=2){
	s2[top++]=s[i];
}
	s=s2;
	*/
	string s2=s;
//	int len=s.length();
	for(int i=0,j=0;i<=(n>>1);++i,j+=2){
		s2[j]=s[i];
	}
	for(int i=(n>>1)+1,j=1;i<n;++i,j+=2){
		s2[j]=s[i];
	}
	s=s2;
}
constexpr int N=2e5+1;
int op[N],x[N];
i64 op2[N*4],x2[N*4];
int op3[N],x3[N];
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	
//	cout.tie(nullptr);
	cin>>n>>m;
	string s;cin>>s;
	/*
	for(int i=1,op,x;i<=m;++i){
	cout<<s<<endl;
	op=re<int>();
	
	if(op==1){
	x=re<int>();
	work1(s,x);
	}else if(op==2){
	x=re<int>();
	work2(s,x);
	}else{
	work3(s);
	}
	}*/
	for(int i=1;i<=m;++i){
		cin>>op[i];
		if(op[i]!=3) cin>>x[i];
	}
	int m2=1,m3=0;op2[1]=1;
	for(int i=1;i<=m;++i){
		if(op[i]==1){
			x2[1]+=x[1];
		}else{
			op3[++m3]=op[i];
			x3[++m3]=x[i];
		}
		if(i&7) x2[1]%=260;
	}x2[1]%=260;
	for(int i=1,it,sum,cnt;i<=m3;++i){
		it=i;sum=0;
		while(it<n&&op3[it]!=3){
			++it;sum+=x3[it];
			if((it-i+1)&7)
				sum%=n;
		}
		sum%=n;
		op2[m2+1]=2;x2[m2+1]=sum;
		op2[m2+2]=3;
		if(op3[it]==3) x2[m2+2]=1;
		m2+=2;
		i=it+1;
	}
	for(int i=m2;i>0;--i){
//		cout<<op2[i]<<" "<<x2[i]<<" ";
		if(op2[i]==1&&x2[i]){
			work1(s,x2[i]);
		}else if(op2[i]==2&&x2[i]){
			work2(s,x2[i]);
		}else if(op2[i]==3&&x2[i]){
			work3(s);
		}
//		cout<<s<<"\n";
	}
	cout<<s;
	return 0;
}
/*
7 1
1357246
3

11 1
ABCdefg0123
1 2

3 1
aB0
2 2
*/
