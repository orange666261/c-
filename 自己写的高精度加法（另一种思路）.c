#include<stdio.h>
#include<string.h>
int main()
{
	int i=0,c[505]={0},d[505]={0},e[509]={0};
	char a[501]={0},b[501]={0};
	scanf("%s",a);
	getchar();
	scanf("%s",b);
	int len1=strlen(a),len2=strlen(b);
	for(i=0;i<len1;i++)
	{
		c[len1-i-1]=a[i]-'0';
	}
	for(i=0;i<len2;i++)
	{
		d[len2-i-1]=b[i]-'0';
	}
	int maxlen=len1>len2?len1:len2;
	int carry=0;
	for(i=0;i<maxlen;i++)
	{
		e[i]+=c[i]+d[i];
		carry=e[i]/10;
		e[i]=e[i]%10;
		while(carry!=0)
		{
			e[i+1]+=carry;
			carry/=10;
		}
	}
	if(e[i]==0)
	{
		maxlen=i-1;
	}
	else if(e[i]!=0)
	{
		maxlen=i;
	}
	for(i=maxlen;i>=0;i--)
	{
		printf("%d",e[i]);
	}
	return 0;
}
