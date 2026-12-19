#include<stdio.h>
int a[1025][1025];
void jie(int x,int y,int len)
{
	if(len==1)
	{
		return;
	}
	int half=len/2;
	for(int i=x;i<x+half;i++)
	{
		for(int j=y;j<y+half;j++)
		{
			a[i][j]=0;
		}
	}
	jie(x+half,y,half);
	jie(x,y+half,half);
	jie(x+half,y+half,half);
}
int main()
{
	int x=0,i=0,j=0,size=1;
	scanf("%d",&x);
	for(i=0;i<x;i++)
	{
		size*=2;
	}
	for(i=0;i<1024;i++)
	{
		for(j=0;j<1024;j++)
		{
			a[i][j]=1;
		}
	}
	jie(0,0,size);
	for(i=0;i<size;i++)
	{
		for(j=0;j<size;j++)
		{
			printf("%d ",a[i][j]);
		}
		printf("\n");
	}
	return 0;
}
