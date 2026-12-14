#include<stdio.h>
typedef struct stduent
{
	char n[100];
	int s;
}stu;
typedef struct zhiling
{
	int a1;
	int s1;
}zl;
int main()
{
	stu a[100005];
	zl b[100005];
	int n=0,i=0,m=0,k=0;
	scanf("%d %d",&n,&m);
	for(i=0;i<n;i++)
	{
		scanf("%d %s",&a[i].s,a[i].n);
	}
	for(i=0;i<m;i++)
	{
		scanf("%d %d",&b[i].a1,&b[i].s1);
	}
	for(i=0;i<m;i++)
	{
		if(a[k].s==0)
		{
			if(b[i].a1==0)
			{
				k-=b[i].s1;
			}
			else
			{
				k+=b[i].s1;
			}
		}
		else
		{
			if(b[i].a1==0)
			{
				k+=b[i].s1;
			}
			else
			{
				k-=b[i].s1;
			}
		}
		k=(k%n+n)%n;
	}
	printf("%s\n",a[k].n);
	return 0;
}
