#include <stdio.h>

int main(void)

{
	int start_balance = 20000;
	int trans[] = {+20000, -5000, -12000, +8000, -25000, -2500, +15000};
	int len = sizeof(trans) / sizeof(trans[0]);
	int final_balance = finalBalance(trans, len, start_balance);
	int deposite_sum = totalDeposits(trans, len);
	
	int large[len];
	int i = 0;
	
	int large_count = copyLarge(trans, i, len, large);

	printf("Final balance: %d\n", final_balance);
	printf("Total deposits: %d\n", deposite_sum);
	printf("Large withdrawals (%d): ", large_count);
	
	for (i = large_count - 1; i >= 0; i--)
	{
		printf("%d ", large[i]);
	}
	
	
	return 0;
}


int finalBalance(int trans[], int n, int balance)
{
	if (n == 0)
	{
		return balance;
	}
	else
	{
		return trans[n - 1] + finalBalance(trans, n -1, balance);
	}
}
/*
 method 2:
int finalBalance(int trans[], int n, int balance) 
{
	if (n == 0) 
	{
     	return balance;
  	}
	else
	{
		return finalBalance(trans, n - 1, balance + trans[n - 1]);		
	}
}	
*/


int totalDeposits(int trans[], int n)
{
	if (n == 0)
	{
		return 0;
	}
	else
	{
		if (trans[n - 1] > 0)
		{
			return trans[n - 1] + totalDeposits(trans, n - 1);
		}
		else
		{
			return 0 + totalDeposits(trans, n - 1);
		}
	}
}



int copyLarge(int trans[], int i, int n, int large[])
{
	if (n == 0)
	{
		return 0;
	}
	else
	{
		if (trans[n - 1] <= -10000)
		{
			large[i] = trans[n - 1];
			i++;
			return 1 + copyLarge(trans, i, n - 1, large);/// k = ?
		}
		else
		{
			return 0 + copyLarge(trans, i, n - 1, large);/// k = ?
		}
	}
}
