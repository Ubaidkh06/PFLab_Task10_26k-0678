#include <stdio.h>

int main(void)
{
	FILE *fptr = fopen("attendance.txt", "wb");
	fprintf(fptr, "%-3d %-15s %3d\n", 1, "Ayesha", 18);
	fprintf(fptr, "%-3d %-15s %3d\n", 2, "Bilal", 14);
	fprintf(fptr, "%-3d %-15s %3d\n", 3, "Hamza", 20);
	fprintf(fptr, "%-3d %-15s %3d\n", 4, "Sana", 12);
	fprintf(fptr, "%-3d %-15s %3d\n", 5, "Zainab", 16);
	fclose(fptr);
	
	int roll;
	char name[16];
	int attendance;
	
	printf("Roll number: ");
	scanf("%d", &roll);
	
	if (roll > 0 && roll < 6)
	{
		fptr = fopen("attendance.txt", "rb+");
	
		fseek(fptr, ((roll - 1) * 24) + 4, SEEK_SET);
		fscanf(fptr, "%s", name);
		printf("%s: ", name);
		
		fscanf(fptr, "%d", &attendance);
		printf("%d / 20 (%0.2f%%)", attendance, ((float)attendance / 20) * 100);
		
		if ((float)attendance / 20 < 0.75)
		{
			printf(" (Short attendance)");
		}		
		
		printf("\nRoll number for leave: ");
		scanf("%d", &roll);
		
		if (roll > 0 && roll < 6)
		{
			
			int lectures;
			
			printf("Lectures: ");
			scanf("%d", &lectures);
			
			fseek(fptr, ((roll - 1) * 24) + 4, SEEK_SET);
			fscanf(fptr, "%s", name);
			printf("%s: ", name);
		
			fscanf(fptr, "%d", &attendance);
			
			fseek(fptr, ((roll - 1) * 24) + 20, SEEK_SET);
			fprintf(fptr, "%3d", attendance + lectures);
			fflush(fptr);			
			fseek(fptr, ((roll - 1) * 24) + 20, SEEK_SET);
			fscanf(fptr, "%d", &attendance);
			printf("now %d / 20 (%0.2f%%)", attendance, ((float)attendance / 20) * 100);
			
			fseek(fptr, -24, SEEK_END);

			fscanf(fptr, "%d", &roll);
			fscanf(fptr, "%s", name);
			fscanf(fptr, "%d", &attendance);
	
			printf("\nLast record: %d %s %d", roll, name, attendance);
		}
		else
		{
			printf("\nEnter correct roll number\n");
		}
		
		fclose(fptr);
	}
	else
	{
		printf("\nEnter correct roll number\n");
	}
}
