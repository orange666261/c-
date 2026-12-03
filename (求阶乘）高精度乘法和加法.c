#include <stdio.h>
int main()
{
    int n;
    scanf("%d", &n);
    int fact[100] = {0}; 
    int sum[100] = {0};
    fact[0] = 1; 
    int len_fact = 1; 
    int len_sum = 1; 
    for (int i = 1; i <= n; i++) 
	{
        int carry = 0; 
        for (int j = 0; j < len_fact; j++) 
		{
            int temp = fact[j] * i + carry; 
            fact[j] = temp % 10;            
            carry = temp / 10; 
        }
        while (carry > 0)
		{
            fact[len_fact] = carry % 10;
            carry /= 10;
            len_fact++; 
        }
        carry = 0;//防御性编程
        int j = 0;
        while (j < len_fact || j < len_sum || carry > 0)
		 {
            int f = (j < len_fact) ? fact[j] : 0; //俩都是为了防止读到超出有效长度部分的垃圾值
            int s = (j < len_sum) ? sum[j] : 0;
            int temp = f + s + carry;
            sum[j] = temp % 10; 
            carry = temp / 10;  
            j++;
        }
        len_sum = j; 
    }
    for (int i = len_sum - 1; i >= 0; i--)
	{
        printf("%d", sum[i]);
    }
    printf("\n");
    return 0;
}
