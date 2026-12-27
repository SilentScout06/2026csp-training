#include<algorithm> 
#include<iostream>
#include<cstring>
#include<cstdio>
using namespace std;
struct oier{
	string ti;
	string name;
}p[4];
int main(){
	p[0].name="Dream";
	p[1].name="Wanderer_01";
	p[2].name="Zeta"; 
	for(int i=0;i<3;++i){
		cin>>p[i].ti;
	}
	sort(p,p+3,[&](oier x,oier y){
		if(x.ti!=y.ti)
			return x.ti<y.ti;
		return x.name<y.name;
	});
	cout<<p[0].name;
	return 0;
}