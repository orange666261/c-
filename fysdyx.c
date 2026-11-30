#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<windows.h>
#define Max_count 100
struct Record
{
	char name[20];
	int ms;
	char date[16];
	char time_str[16];
};
int load_records(struct Record res[],int max_count)
{
	FILE *fp;
	if((fp=fopen("C:/Users/黄亮/Desktop/score.txt","r"))==NULL)
	{
		printf("文件打开失败") ;
		exit(1); 
	}
	int cnt=0;
	while(cnt<max_count)
	{
		int ret=fscanf(fp,"%s %d %s %s",res[cnt].name,&res[cnt].ms,res[cnt].date,res[cnt].time_str);
		if(ret!=4)
		{
			break;
		}
		cnt++;
	}
	fclose(fp);
	return cnt;
}
void show_records(struct Record rec[],int count)
{
	int i;
	printf("编号\t姓名\t反应时间（ms）\t记录时间\n---------------------------------------------\n");
	for(i=0;i<count;i++)
	{
		printf("%d\t%s\t%d\t%s %s\n",i,rec[i].name,rec[i].ms,rec[i].date,rec[i].time_str);
	}
}
void add_records(struct Record res[],int *count,struct Record new_rec,int max_count)
{
	if(*count>=max_count)
	{
		printf("记录已满，无法添加！\n");
		return;
	}
	res[*count]=new_rec;
	FILE *fp=fopen("C:/Users/黄亮/Desktop/score.txt","a");
	if(fp!=NULL)
	{
		fprintf(fp,"%s %d %s %s\n",new_rec.name,new_rec.ms,new_rec.date,new_rec.time_str);
		fclose(fp);
	}
	(*count)++;
}
int main()
{
	DWORD start,end;
	struct Record rec[Max_count];
	int total=load_records(rec,Max_count),k,delay_ms;
	char w;
	while(1)
	{
		total=load_records(rec,Max_count);
		printf("已从score.txt中读取%d条记录。\n",total);
		printf("----------反应速度测试----------\n1.开始游戏\n2.查看成绩\n0.退出\n请选择：");
		scanf("%d",&k);
		getchar();
		if(k==1)
		{
			srand((unsigned int)time(NULL));
			printf("\n\n(随机等待...)\n\n");
			delay_ms=(rand()%2000)+1000;
			Sleep(delay_ms);
			printf("现在按Enter！");
			start=GetTickCount();
			getchar();
			end=GetTickCount();
			printf("你的反应时间为：%lu毫秒\n",end-start);
			printf("是否保存本次成绩？(y or n):");
			scanf("%c",&w);
			if(w=='y')
			{
				struct Record temp;
				printf("请输入姓名：");
				scanf("%s",temp.name);
				temp.ms=(int)(end-start);
				time_t t=time(NULL);
				struct tm *tm_info=localtime(&t);
				strftime(temp.date,sizeof(temp.date),"%Y-%m-%d",tm_info);
				strftime(temp.time_str,sizeof(temp.time_str),"%H:%M:%S",tm_info);
				add_records(rec,&total,temp,Max_count);
				printf("成绩已保存到score.txt。\n");
			}
			else if(w=='n')
			{
				continue;
			}
			else
			{
				printf("输入错误！");
				break;;
			}
		}
		else if(k==2)
		{
			show_records(rec,total);
		}
		else if(k==0)
		{
			break;
		}
		else
		{
			printf("选择无效！\n");
		}
	}
	return 0;
}
