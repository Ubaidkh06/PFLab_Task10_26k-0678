#include <stdio.h>

int main(void)
{
	int ids[] = {101, 102, 103, 104, 105, 106};
	int heights[] = {45, 120, 78, 200, 95, 150};
	int n = sizeof(heights) / sizeof(heights[0]);
	int target;
	int search_index;
	int i;
	
	printf("heights before: ");
	for (i = 0; i < n; i++)
	{
		printf("%d ", heights[i]);
	}
	
	grow(heights, n);
	
	printf("\nheights after: ");
	for (i = 0; i < n; i++)
	{
		printf("%d ", heights[i]);
	}
	
	printf("\ntallest building: %d", ids[tallest(heights, n)]);
	
	printf("\nEnter height to search for building: ");
	scanf("%d", &target);
	
	search_index = search(heights, n, target);
	if (search_index == -1)
	{
		printf("\nNot found");
	}
	else
	{
		printf("building %d", ids[search_index]);
	}
	
	
	
	return 0;
}



void grow(int heights[], int n)
{
	if (n == 0)
	{
		return;
	}
	else
	{
		heights[n - 1] *= 1.1;
		grow(heights, n - 1);
	}
}



int tallest(int heights[], int n)
{
	int index1;
	
	if (n == 0)
	{
		return 0;
	}
	else
	{
		index1 = tallest(heights, n - 1);
	}
	
	if (heights[n - 1] > heights[index1])
	{
		return n - 1;
	}
	else
	{
		return index1;
	}
}


int search(int heights[], int n, int target)
{
	int index = -1;
	
	if (n == 0)
	{
		return -1;
	}
	else
	{
		if (heights[n - 1] == target)
		{
			return n - 1;
		}
		else
		{
			index = search(heights, n - 1, target);
		}
		
		return index;
	}
}

