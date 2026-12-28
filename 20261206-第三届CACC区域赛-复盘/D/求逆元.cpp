using i64=long long;
// 扩展欧几里得算法 
i64 exgcd(i64 a,i64 b,i64 &x,i64 &y){
	if(!b){
		x=1;y=0;
		return a;
	}else{
		i64 d=exgcd(b,a%b,y,x);
		y-=(a/b)*x;
		return d;
	}
}
i64 inv(i64 a,i64 mod){
	i64 x,y;
	if(exgcd(a,mod,x,y)!=1)
		return -1;
	return (x%mod+mod)%mod;
}
/*
素数 p 的情形,且gcd(a,p)=1
此时，由 费马小定理 可知对于任意 𝑎 与𝑝 互素 

𝑎*( a^(p-2) )=𝑎^(𝑝−1) = 1(mod p). 

根据逆元的唯一性
𝑎^(−1) mod p 就等于 𝑎^(𝑝−2)mod p  
*/
