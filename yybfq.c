#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<windows.h>
#include<time.h>
typedef struct Song
{
	int id;
	char title[100];
	char artist[50];
	char filepath[300];
	struct Song *next;
}Song;
typedef struct PlaylistManager
{
	Song *head;
	Song *tail;
	Song *current;//当前播放的歌曲
	int song_count;
}PlaylistManager;
void init_manager(PlaylistManager *man)//音乐播放器初始化
{
	man->head=NULL;
	man->tail=NULL;
	man->current=NULL;
	man->song_count=0;
}
void add_song(PlaylistManager *manager,const char *title,const char *artist,const char *filepath)
{
	Song *new_code=(Song *)malloc(sizeof(Song));
	strcpy(new_code->title,title);
	strcpy(new_code->artist,artist);
	strcpy(new_code->filepath,filepath);
	new_code->id=manager->song_count+1;
	new_code->next=NULL;
	if(manager->head==NULL)//列表为空则新歌曲是头也是尾
	{
		manager->head=new_code;
		manager->tail=new_code;
	}
	else
	{
		manager->tail->next=new_code;//永远都是变成倒数第二的先指向新歌曲，不然就找不到原本的最后一首歌来连上了
		manager->tail=new_code;
	}
	manager->song_count++;
}
int load_songs_from_file(PlaylistManager *manager,const char *filename)
{
	FILE *fp=fopen(filename,"r");//fopen的第一个参数我直接填字符串就行，因为字符串在c中本身就是const char *类型
	//你传进来的是char *也可以，因为char *比const char *还宽松，要用的时候函数的参数直接填字符串就行（也就是填文件名）
	if(fp==NULL)
	{
		printf("文件%s打开失败！\n",filename);
		return 0;
	}
	char t[100],a[50],p[300];
	int cnt=0;
	while(fscanf(fp,"%s %s %s",t,a,p)==3)//从文件里面读取歌曲
	{
		add_song(manager,t,a,p);
		printf("已添加歌曲%s-%s\n",t,a);
		cnt++;
	}
	fclose(fp);//记住打开文件一定要关闭
	printf("从文件成功加载%d首歌曲\n",cnt);
	return cnt;
}
void display_playlist(PlaylistManager *manager)
{
	if(manager->song_count==0)
	{
		printf("播放列表为空！\n");
		return;//在无返回值的函数中写这个意思是立刻结束这个函数，返回到调用它的地方
	}
	printf("\n播放列表（%d首歌曲）\n",manager->song_count);
	Song *p=manager->head;
	int idx=1;//这个是歌曲的序号
	while(p!=NULL)
	{
		printf("%d.%-15s-%-12s (%s)\n",idx,p->title,p->artist,p->filepath);
		p=p->next;
		idx++;
	}
}
int delete_songs_by_title(PlaylistManager *manager,const char *title)
{
	if(manager->head==NULL)
	{
		return 0;
	}
	Song *p=manager->head,*pre=NULL;
	int del_cnt=0;
	while(p!=NULL)
	{
		if(strcmp(p->title,title)==0)
		{
			if(pre==NULL)
			{
				manager->head=p->next;
			}
			else
			{
				pre->next=p->next;//先把要被删的歌的前面断了，并且把pre指向到被删的歌的下一首歌
			}
			if(p==manager->tail)//若p是尾指针，那么此时tail仍悬在free掉的节点上，若不将其更新为pre那首歌，后续追加歌曲时就是野指针写入，会崩溃或者数据错乱
			{
				manager->tail=pre;
			}
			Song *temp=p;
			p=p->next;//防止p变成野指针，并且移动p到下一首歌，此时p与pre仍是一前一后的关系
			printf("删除歌曲：%s-%s（path：%s）\n",temp->title,temp->artist,temp->filepath);
			free(temp);
			manager->song_count--;
			del_cnt++;
		}
		else//未匹配就往后遍历
		{
			pre=p;//前面的先挪上来
			p=p->next;
		}
	}
	printf("共删除%d首标题为\"%s\"的歌曲\n",del_cnt,title);
	return del_cnt;
}
void play_audio_windows(const char *filename)
{
	char command[512];
	sprintf(command,"start \"\" \"%s\"",filename);//这个是在把调用系统默认播放器播放音频的命令写入command,不用strcpy是因为他不能像sprintf那样有格式的输入字符串
	//并且strcpy是纯复制，没得像sprintf一样写入变量
	int ret=system(command);//system函数用于暂停程序并执行括号内的命令,命令执行失败会返回非0退出码
	if(ret!=0)
	{
		printf("播放失败，请检查文件是否存在或格式是否支持。\n");
	}
}
int play_song_by_title(PlaylistManager *manager,const char *title)
{
	Song *p=manager->head;
	while(p!=NULL)
	{
		if(strcmp(p->title,title)==0)//字符串比较函数，完全相同返回0
		{
			manager->current=p;
			printf("Found File！！已播放标题为\"%s\"的歌曲\n",p->title);
			play_audio_windows(p->filepath);
			return 1;
		}
		p=p->next;//不对就下一首
	}
	printf("未找到该歌曲！\n");
	return 0;
}
int export_playlist(PlaylistManager *manager,const char *filename)
{
	FILE *fp=fopen(filename,"w");
	if(fp==NULL)
	{
		printf("无法打开导出文件！\n");
		return 0;
	}
	Song *p=manager->head;
	int cnt=0;
	while(p!=NULL)
	{
		fprintf(fp,"%s %s %s\n",p->title,p->artist,p->filepath);
		p=p->next;
		cnt++;
	}
	fclose(fp);
	printf("已保存%d首歌曲到文件：%s\n",cnt,filename);
	return cnt;// 可用于显示成功导出多少歌曲
}
int play_song_random(PlaylistManager *manager)
{
	if(manager->song_count==0)
	{
		printf("歌单为空，无法随机播放\n");
		return 0;
	}
	srand((unsigned int)time(NULL));//先用srand生成一个随机数
	int r=rand()%manager->song_count;//后面这个rand（）就是生成的这个随机数，直接用就行
	Song *p=manager->head;
	for(int i=0;i<r;i++)
	{
		p=p->next;
	}
	manager->current=p;
	printf("随机播放：%s-%s\n",p->title,p->artist);
	play_audio_windows(p->filepath);
	return 1;
}
int insert_song_at(PlaylistManager *manager,int position,const char *title,const char *artist,const char *filepath)
{
	if(position<1||position>manager->song_count+1)
	{
		printf("插入位置非法！\n");
		return 0;
	}
	Song *new_code=(Song *)malloc(sizeof(Song));
	strcpy(new_code->title,title);
	strcpy(new_code->artist,artist);
	strcpy(new_code->filepath,filepath);
	new_code->next=NULL;//置空是因为刚malloc出来的next里面是随机垃圾值，直接用会炸
	if(position==1)
	{
		new_code->next=manager->head;
		manager->head=new_code;
		if(manager->song_count==0)
		{
			manager->tail=new_code;
		}
	}
	else if(position==manager->song_count+1)
	{
		manager->tail->next=new_code;
		manager->tail=new_code;
	}
	else
	{
		Song *p=manager->head;
		for(int i=1;i<position-1;i++)
		{
			p=p->next;
		}//p最后指向要插入的前一个位置
		new_code->next=p->next;//new_code的next指向原本位置的歌曲
		p->next=new_code;//然后前一个位置的next指向new_code
	}
	manager->song_count++;
	return 1;
}
void clear_playlist(PlaylistManager *manager)
{
	Song *p=manager->head;
	while(p!=NULL)//必须先free掉这些歌曲占的内存先，不然长时间运行程序会崩溃
	{
		Song *temp=p;
		p=p->next;
		free(temp);
	}
	manager->head=NULL;
	manager->tail=NULL;
	manager->current=NULL;
	manager->song_count=0;
	printf("播放列表已清空\n");
}
void pause_enter()
{
	printf("按回车键继续...\n");
	getchar();
}
void trim_newline(char *str)
{
	int len=strlen(str);
	if(len>0&&str[len-1]=='\n')
	{
		str[len-1]='\0';
	}
}
int main()
{
	PlaylistManager manager;
	init_manager(&manager);
	printf("正在从文件加载歌曲...\n");
	load_songs_from_file(&manager,"song_list.txt");
	printf("已加载%d首示例歌曲\n",manager.song_count);
	int op;
	while(1)
	{
		system("cls");//这个是Windows下清屏的命令，用于把控制台屏幕清空
		printf("============链表音乐播放器管理器============\n");
		printf("1.人工添加歌曲\n");
		printf("2.显示播放列表\n");
		printf("3.删除歌曲（按标题）\n");
		printf("4.播放歌曲（按标题）\n");
		printf("5.导出歌单\n");
		printf("6.随机播放歌曲\n");
		printf("7.在指定位置添加歌曲\n");
		printf("8.清空播放列表\n");
		printf("0.退出程序\n");
		printf("请选择操作（0-8）：");
		scanf("%d",&op);
		getchar();
		if(op==0)
		{
			clear_playlist(&manager);
			printf("程序退出\n");
			break;
		}
		else if(op==1)
		{
			char t[100],a[50],fp[300];
			printf("输入歌名：");
			fgets(t,sizeof(t),stdin);
			trim_newline(t);
			printf("输入歌手：");
			fgets(a,sizeof(a),stdin);
			trim_newline(a);
			printf("输入音频路径：");
			fgets(fp,sizeof(fp),stdin);
			trim_newline(fp);
			add_song(&manager,t,a,fp);
			printf("已添加歌曲：%s-%s\n",t,a);
			pause_enter();
			
		}
		else if(op==2)
		{
			display_playlist(&manager);
			pause_enter();
		}
		else if(op==3)
		{
			char title[100];
			printf("请输入要删除的歌曲标题：");
			fgets(title,sizeof(title),stdin);
			trim_newline(title);
			delete_songs_by_title(&manager,title);
			pause_enter();
		}
		else if(op==4)
		{
			char title[100];
			printf("请输入要播放的歌曲标题：");
			fgets(title,sizeof(title),stdin);
			trim_newline(title);
			play_song_by_title(&manager,title);
			pause_enter();
		}
		else if(op==5)
		{
			char fname[300];
			printf("请输入要导出的目标文件名：");
			fgets(fname,sizeof(fname),stdin);
			trim_newline(fname);
			export_playlist(&manager,fname);
			pause_enter();
		}
		else if(op==6)
		{
			play_song_random(&manager);
			pause_enter();
		}
		else if(op==7)
		{
			int pos;
			char t[100],a[50],fp[300];
			printf("输入插入位置（从1开始）：");
			scanf("%d",&pos);
			getchar();
			printf("输入歌名：");
			fgets(t,sizeof(t),stdin);
			trim_newline(t);
			printf("输入歌手：");
			fgets(a,sizeof(a),stdin);
			trim_newline(a);
			printf("输入音频路径：");
			fgets(fp,sizeof(fp),stdin);
			trim_newline(fp);
			insert_song_at(&manager,pos,t,a,fp);
			pause_enter();
		}
		else if(op==8)
		{
			clear_playlist(&manager);
			pause_enter();
		}
		else
		{
			printf("无效选项！\n");
			pause_enter();
		}
	}
	return 0;
}
