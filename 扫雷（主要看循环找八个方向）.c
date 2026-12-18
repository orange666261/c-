#include<stdio.h>
int pan(char (*b)[100],int i,int j,int m,int n)
{
	int cnt=0;
	int dx[8]={1,1,1,0,0,-1,-1,-1},dy[8]={-1,0,1,-1,1,-1,1,0};
	for(int k=0;k<8;k++)
	{
		int ni=i+dy[k];
		int nj=j+dx[k];
		if(ni>=0&&ni<n&&nj>=0&&nj<m&&b[ni][nj]=='*')
		{
			cnt++;
		}
	}
	return cnt;
}
int main()
{
	int n=0,i=0,j=0,m=0,a[100][100];
	char b[100][100]={0};
	scanf("%d %d",&n,&m);
	getchar();
	for(i=0;i<n;i++)
	{
		for(j=0;j<m;j++)
		{
			scanf("%c",&b[i][j]);
		}
		getchar();
	}
	for(i=0;i<n;i++)
	{
		for(j=0;j<m;j++)
		{
			if(b[i][j]!='*')
			{
				a[i][j]=pan(b,i,j,m,n);
			}
		}
	}
	for(i=0;i<n;i++)
	{
		for(j=0;j<m;j++)
		{
			if(b[i][j]=='*')
			{
				printf("*");
			}
			else
			{
				printf("%d",a[i][j]);
			}
		}
		printf("\n");
	}
	return 0;
}
