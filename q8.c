#include <stdio.h>

int main(void)
{
	int start = 70;
	int change[] = {+5, -8, -10, -12, +4, +6, +3, +7, -2, +5};
	int score[10] = {0};
	
	int i = 0;
	int n = 10;
	buildScores(change, score, i, n, start);
	printf("Daily scores: ");
	for (i = 0; i < n; i++)
	{
		printf("%d ", score[i]);
	}
	
	int low_count = countLow(score, n);
	
	printf("\nDays below 50: %d\n", low_count);
	
	
	reverse(score, 0, n - 1);
	printf("Latest first: ");
	
	for (i = 0; i < n; i++)
	{
		printf("%d ", score[i]);
	}
	

}



void buildScores(int change[], int score[], int i, int n, int current)
{
	if (i == n)
	{
		return; 
	}
	else
	{
		score[i] = current + change[i];
		current = score[i];
		i++;
		buildScores(change, score, i, n, current);	
	}
	return;
}


int countLow(int score[], int n)
{
	if (n == 0)
	{
		return 0;
	}
	else
	{
		if (score[n - 1] < 50)
		{
			return 1 + countLow(score, n - 1);
		}
		else
		{
			return 0 + countLow(score, n - 1);
		}
	}
}



void reverse(int arr[], int left, int right)
{
	int temp;
	if (left >= right)
	{
		return;
	}
	else
	{
		temp = arr[right];
		arr[right] = arr[left];
		arr[left] = temp;
		left++;
		right--;
		reverse(arr, left, right);
	}
	return;
}
