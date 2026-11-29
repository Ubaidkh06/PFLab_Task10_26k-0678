#include <stdio.h>

int main(void)
{
	FILE *fptr = fopen("temperature.txt", "wb");
	
	int i;
	char name[10];
	float temp;
	
	for (i = 0; i < 5; i++)
	{
		printf("Input name of city %d: ", i + 1);
		scanf("%9s", &name);
		
		printf("Input teamperature of city %d: ", i + 1);
		scanf("%f", &temp);
		
		fprintf(fptr, "%-10s %5.1f\n", name, temp);
	}
	fclose(fptr);
	
	fptr = fopen("temperature.txt", "rb+");
	
	int city;
	
	do
	{
		printf("City number: ");
		scanf("%d", &city);
	} while ( city > 5 || city < 1);
	
	fseek(fptr, (city - 1) * 17, SEEK_SET);
	fscanf(fptr, "%s", name);
	fscanf(fptr, "%f", &temp);
	printf("%s %0.1f\n", name, temp);
	
	do
	{
		printf("City number to correct: ");
		scanf("%d", &city);
	} while ( city > 5 || city < 1);
	
	printf("New temperature: ");
	scanf("%f", &temp);
	
	fseek(fptr, ((city - 1) * 17) + 11, SEEK_SET);
	fprintf(fptr, "%5.1f", temp);
	
	rewind(fptr);
	
	int hot = 0;
	int hot_index = 0;
	for (i = 1; i <= 5; i++)
	{
		fseek(fptr, ((i - 1) * 17) + 11, SEEK_SET);
		fscanf(fptr, "%f", &temp);
		
		if (temp > hot)
		{
			hot = temp;
			hot_index = i;	
		}		
	}
	
	fseek(fptr, (hot_index - 1) * 17, SEEK_SET);
	fscanf(fptr, "%s", name);
	fscanf(fptr, "%f", &temp);
	printf("Hottest city: %s (%0.1f)", name, temp);
		
	
	fclose(fptr);
}
