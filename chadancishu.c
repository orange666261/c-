#include<stdio.h>
#include<string.h>
#include<ctype.h>
int main()
{
	int i=0,j=0,b=-1,c=0;
	char n[11],s[1000001];
	char *p=n,*q=s;
	scanf("%s",n);
	getchar();//记得吃掉换行，不然就会直接跳过输入第二行内容
	fgets(s,sizeof(s),stdin);//用fgets是为了读取一整行带空格的字符串
	int ns=strlen(s),nn=strlen(n);
	for(i=0;i<=ns-nn;i++)
	{
		int match=1;
		for(int j=0;j<nn;j++)
		{
			if(*(q+i+j)!=*(p+j)&&tolower(*(q+i+j))!=*(p+j)&&toupper(*(q+i+j))!=*(p+j))//前面那个函数是转小写，后面那个函数是转大写
			{
				match=0;
				break;
			}
		}
		if(match)
		{
			int l=(i==0)||(*(q+i-1)==' '),r=(i+nn==ns)||(*(q+i+nn)==' ');
			if(r&&l)//判断是否为独立单词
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
