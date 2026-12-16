#include<stdio.h>
#include<stdlib.h>
int a[5000000];
int cmp(const void *a,const void *b)
{
	int x=*(int *)a;
	int y=*(int *)b;
	return x-y;
}
int main()
{
	int n=0,i=0;
	scanf("%d",&n);
	for(i=0;i<n;i++)
	{
		scanf("%d",&a[i]);
	}
	for(i=0;i<n;i++)
	qsort(a,n,sizeof(int),cmp);
	int m=1;
	for(i=1;i<n;i++)
	{
		if(a[i]!=a[i-1])
		{
			a[m++]=a[i];
		}
	}
	printf("%d\n",m);
	for(i=0;i<m;i++)
	{
		printf("%d ",a[i]);
	}
	return 0;
}
