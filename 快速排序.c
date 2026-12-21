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
	int n=0,i=0,k=0;
	scanf("%d %d",&n,&k);
	for(i=0;i<n;i++)
	{
		scanf("%d",&a[i]);
	}
	qsort(a,n,sizeof(int),cmp);
	printf("%d",a[k]);
	return 0;
}
