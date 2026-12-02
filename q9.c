#include <stdio.h>

int markZone(char map[][5], int r, int c, char label);

int main(void)
{
	float temp[5][5] = {{2.1, -1.5, -2.0, 3.0, 4.2}, {1.8, -0.5, 2.5, 3.1, -1.0}, {3.3, 2.0, 1.5, -0.8, -2.0}, {-1.2, 3.4, 4.0, 3.8, -0.6}, {-2.5, -3.1, 5.1, 6.0, 4.7}};
	
	char map[5][5];
	int i, j;
	for (i = 0; i < 5; i++)
	{
		for(j = 0; j < 5; j++)
		{
			if (temp[i][j] < 0)
			{
				map[i][j] = '*';
			}
			else
			{
				map[i][j] = '.';
			}
		}
	}
	
	
	
	char label = 'A';
	int num;
	for (i = 0; i < 5; i++)
	{
		for(j = 0; j < 5; j++)
		{
			if (map[i][j] == '*')
			{
				num = markZone(map, i, j, label); // i = 0, j = 1
				printf("Zone %c: %d\n", label, num);
				label++;
			}
		}
	}
	
	printf("\nTotal zones: %d\n", label - 'A');
	
	for (i = 0; i < 5; i++)
	{
		for(j = 0; j < 5; j++)
		{
			printf("%c ", map[i][j]);
		}
		printf("\n");
	}

}



int markZone(char map[][5], int r, int c, char label)
{
	if (map[r][c] != '*' || r >= 5 || c >= 5 || r < 0 || c < 0)
	{
		return 0;
	}
	else
	{
		map[r][c] = label;
		return 1 + markZone(map, r + 1, c, label) + markZone(map, r - 1, c, label) + markZone(map, r, c + 1, label) + markZone(map, r, c - 1, label);
	}
}


		//printf("\n\n----- hiiiiiiiiiiiiiii ------------\n\n");

