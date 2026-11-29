#include <stdio.h>

int main(void)
{
	FILE *fptr = fopen("hotel.txt", "wb");
	int i;
	
	for (i = 0; i < 10; i++)
	{
		fprintf(fptr, "%3d %c %-20s %2d %8.2f\n", 101 + i, 'F', "-", 0, 8000);
	}
	fclose(fptr);
	
	fptr = fopen("hotel.txt", "rb+");
	
	// 1st check in
	int room;
	char name[20];
	int nights;
	char status;
	
	printf("Check-in room: ");
	scanf("%d", &room);
	printf("Name: ");
	scanf("%19s", name);
	printf("Nights: ");
	scanf("%d", &nights);
	
	fseek(fptr, ((room - 101) * 39) + 4, SEEK_SET);
	fscanf(fptr, " %c", &status);
	
	if (status == 'F')
	{
		fseek(fptr, ((room - 101) * 39) + 4, SEEK_SET);
		fprintf(fptr, "%c", 'B');
		
		fseek(fptr, 1, SEEK_CUR);
		fprintf(fptr, "%-20s", name);
		
		fseek(fptr, 1, SEEK_CUR);
		fprintf(fptr, "%2d", nights);	
		
		printf("Room %d booked\n", room);
	}
	else
	{
		printf("Room already booked");
	}

	// 2nd check in
	printf("Check-in room: ");
	scanf("%d", &room);
	printf("Name: ");
	scanf("%19s", name);
	printf("Nights: ");
	scanf("%d", &nights);
	
	fseek(fptr, ((room - 101) * 39) + 4, SEEK_SET);
	fscanf(fptr, " %c", &status);
	
	if (status == 'F')
	{
		fseek(fptr, ((room - 101) * 39) + 4, SEEK_SET);
		fprintf(fptr, "%c", 'B');
		
		fseek(fptr, 1, SEEK_CUR);
		fprintf(fptr, "%-20s", name);
		
		fseek(fptr, 1, SEEK_CUR);
		fprintf(fptr, "%2d", nights);	
		
		printf("Room %d booked\n", room);
	}
	else
	{
		printf("Room already booked\n");
	}
		
	
	// search
	rewind(fptr);
	
	char guests[10][21];
	int rooms[10];
	char name_s[21];
	int flag = 0;
	
	for (i = 1; i <= 10; i++)
	{
		fseek(fptr, (i - 1) * 39, SEEK_SET);
		fscanf(fptr, "%d", &rooms[i - 1]);
		
		fseek(fptr, ((i - 1) * 39) + 6, SEEK_SET);
		fscanf(fptr, "%s", guests[i - 1]);
	}
	
	printf("Search name: ");
	scanf("%s", name_s);
	for (i = 0; i < 10; i++)
	{
		if (strcmp(guests[i], name_s) == 0)
		{
			printf("%s is in room %d\n", name_s, 101 + i);
			flag = 1;
			break;
		}
	}	
	
	if (flag == 0)
	{
		printf("%s not in any room\n", name_s);
	}
	
	//check out
	printf("Check-out room: ");
	scanf("%d", &room);
	printf("Bill: ");
	
	fseek(fptr, ((room - 101) * 39) + 4, SEEK_SET);
	fprintf(fptr, "%c", 'F');
	
	fseek(fptr, 1, SEEK_CUR);
	fprintf(fptr, "%-20s", "-");
	
	fseek(fptr, 1, SEEK_CUR);
	fscanf(fptr, "%2d", &nights);
	
	fseek(fptr, -2, SEEK_CUR);
	fprintf(fptr, "%2d", 0);
	
	printf("%d x 8000.00 = %0.2f", nights, 8000 * (float)nights);
}
