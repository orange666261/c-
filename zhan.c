#include<stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct
{
	char bracket;
	int position;
}StackElem;
typedef struct
{
	StackElem *data;
	int top;
	int capacity;
	int max_capacity;
}Stack;
void stackInit(Stack *stack,int init_capacity,int max_capacity)
{
	stack->data=(StackElem *)malloc(init_capacity*sizeof(StackElem));
	stack->top=-1;
	stack->capacity=init_capacity;
	stack->max_capacity=max_capacity;
}
int stackPush(Stack *stack,char bracket,int position)
{
	if(stack->top+1>=stack->capacity)
	{
		if(stack->capacity>=stack->max_capacity)
		{
			return 0;
		}
		int new_cap=stack->capacity*2;
		if(new_cap>stack->max_capacity)
		{
			new_cap=stack->max_capacity;
		}
		StackElem *new_data=(StackElem *)realloc(stack->data,new_cap*sizeof(StackElem));
		if(!new_data)
		{
			return 0;
		}
		stack->data=new_data;
		stack->capacity=new_cap;
	}
	stack->top++;
	stack->data[stack->top].bracket=bracket;
	stack->data[stack->top].position=position;
	return 1;
}
int stackPop(Stack *stack,StackElem *elem)
{
	if(stack->top==-1)
	{
		return 0;
	}
	*elem=stack->data[stack->top];
	stack->top--;
	return 1;
}
int stackIsEmpty(const Stack *stack)
{
	return stack->top==-1;
}
void stackDestroy(Stack *stack)
{
	free(stack->data);
	stack->data=NULL;
	stack->top=-1;
}
int jsonBracketCheckBasic(const char *json_str)
{
	Stack stack;
	stackInit(&stack,10,100);
	for(int i=0;json_str[i]!='\0';i++)
	{
		char c=json_str[i];
		if(c=='{'||c=='[')
		{
			stackPush(&stack,c,i);
		}
		else if(c=='}'||c==']')
		{
			if(stackIsEmpty(&stack))
			{
				stackDestroy(&stack);
				return 0;
			}
			StackElem elem;
			stackPop(&stack,&elem);
			if((c=='}'&&elem.bracket!='{')||(c==']'&&elem.bracket!='['))
			{
				stackDestroy(&stack);
				return 0;
			}
		}
	}
	int result=stackIsEmpty(&stack)?1:0;
	stackDestroy(&stack);
	return result;
}
int jsonBracketCheckAdvanced(const char *json_str)
{
	Stack stack;
	stackInit(&stack,10,100);
	int in_string=0;
	int is_escaped=0;
	for(int i=0;json_str[i]!='\0';i++)
	{
		char c=json_str[i];
		if(in_string)
		{
			if(is_escaped)
			{
				is_escaped=0;
			}
			else if(c=='\\')
			{
				is_escaped=1;
			}
			else if(c=='"')
			{
				in_string=0;
			}
		}
		else
		{
			if(c=='"')
			{
				in_string=1;
			}
			else if(c=='{'||c=='[')
			{
				stackPush(&stack,c,i);
			}
			else if(c=='}'||c==']')
			{
				if(stackIsEmpty(&stack))
				{
					stackDestroy(&stack);
					return 0;
				}
				StackElem elem;
				stackPop(&stack,&elem);
				if((c=='}'&&elem.bracket!='{')||(c==']'&&elem.bracket!='['))
				{
					stackDestroy(&stack);
					return 0;
				}
			}
		}
	}
	if(in_string||!stackIsEmpty(&stack))
	{
		stackDestroy(&stack);
		return 0;
	}
	stackDestroy(&stack);
	return 1;
}
int main()
{
	char json_str[1024];
	if(fgets(json_str,sizeof(json_str),stdin)!=NULL)
	{
		json_str[strcspn(json_str,"\n")]=0;
		int basic_res=jsonBracketCheckBasic(json_str);
		int adv_res=jsonBracketCheckAdvanced(json_str);
		printf("%d %d\n",basic_res,adv_res);
	}
	return 0;
}
