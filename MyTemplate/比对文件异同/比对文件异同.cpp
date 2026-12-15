#include<iostream>
#include<fstream>
#include<cstdio>
#include<ctime>
#include<chrono>
#include<random>
using namespace std;
#define TIME chrono::system_clock::now().time_since_epoch().count()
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
//	putchar('\n');
}
template<typename W,typename...Args>
void wr(W &a,Args&...args){
	wr(a);
	putchar(' ');
	wr(args...);
}
void compareFiles(string file1,string file2){
	ifstream f1(file1),f2(file2);
	if(!f1.is_open()||!f2.is_open()){
		cerr<<"无法打开文件\n";
		return ;
	}
	string line1,line2;
	int lineNum=1;
	bool differenceFound=0;
	while(getline(f1,line1)&&getline(f2,line2)){
		if(line1!=line2){
			differenceFound=true;
			cout<<"第 "<<lineNum<<" 行不同: \n";
			cout<<"文件1："<<line1<<"\n";
			cout<<"文件2："<<line2<<"\n";
		}
		++lineNum;
	}
	while(getline(f1,line1)){
		differenceFound=true;
		cout<<"文件1多出的行"<<lineNum<<": "<<line1<<"\n";
		++lineNum;
	}
	while(getline(f2,line2)){
		differenceFound=true;
		cout<<"文件2多出的行"<<lineNum<<": "<<line2<<"\n";
		++lineNum;
	}
	if(!differenceFound){
		cout<<"两文件完全相同\n";
	}
}
int main(){
	mt19937 gen(TIME);
	string filePath1="P1177_1.out";
	string filePath2="P1177_1.txt";
	compareFiles(filePath1,filePath2);
	return 0;
}
