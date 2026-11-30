#include<stdio.h>
#include<string.h>
#include<ctype.h>
int main()
{
	int i=0,j=0,b=-1,c=0;
	char n[11],s[1000001];
	char *p=n,*q=s;
	scanf("%s",n);
	getchar();
	fgets(s,sizeof(s),stdin);
	int ns=strlen(s),nn=strlen(n);
	for(i=0;i<=ns-nn;i++)
	{
		int match=1;
		for(int j=0;j<nn;j++)
		{
			if(*(q+i+j)!=*(p+j)&&tolower(*(q+i+j))!=*(p+j)&&toupper(*(q+i+j))!=*(p+j))
			{
				match=0;
				break;
			}
		}
		if(match)
		{
			int l=(i==0)||(*(q+i-1)==' '),r=(i+nn==ns)||(*(q+i+nn)==' ');
			if(r&&l)
			{
				if(c==0)
				{
					b=i;
				}
				c++;
			}
		}
	}
	if(b==-1)
	{
		printf("-1");
	}
	else
	{
		printf("%d %d",c,b);
	}
	return 0;
}
