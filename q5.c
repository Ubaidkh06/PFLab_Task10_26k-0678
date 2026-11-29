#include <stdio.h>

int main(void)
{
	// prototypes:
	void new_category();
	void latest_2();
	void fix();
	
	FILE *fptr = fopen("expenses.txt", "wb+");
	
	fprintf(fptr, "%-12s %9.2f\n", "Food", 1200.00);
	fprintf(fptr, "%-12s %9.2f\n", "Transport", 500.00);
	fprintf(fptr, "%-12s %9.2f\n", "Books", 850.00);
	fprintf(fptr, "%-12s %9.2f\n", "Mobile", 300.00);
	fflush(fptr);
	
	new_category();
	latest_2();
	fix();
	
	rewind(fptr);
	
	char category[13];
	float amount = 0;
	float total = 0;
	
	while (fscanf(fptr, "%s", category) != EOF)
	{
		fscanf(fptr, "%f", &amount);
		printf("%s %0.2f\n", category, amount);
		total += amount;
	}
	printf("Total: %0.2f", total);
	fclose(fptr);
}

void new_category()
{
	char category[13];
	float amount;
	
	FILE *fptr = fopen("expenses.txt", "ab");
	printf("Category: ");
	scanf("%s", category);
	printf("Amount: ");
	scanf("%f", &amount);
	
	fseek(fptr, 0, SEEK_END);
	fprintf(fptr, "%-12s %9.2f\n", category, amount);
	
	
	fclose(fptr);
}

void latest_2()
{
	char category[13];
	float amount;
	
	FILE *fptr = fopen("expenses.txt", "rb+");
	fseek(fptr, -2 * 23, SEEK_END);
	printf("Latest two: ");
	
	fscanf(fptr, "%12s", category);
	fscanf(fptr, "%f", &amount);
	printf("%s %0.2f, ", category, amount);
	
	fscanf(fptr, "%12s", category);
	fscanf(fptr, "%f", &amount);
	printf("%s %0.2f\n", category, amount);
	
	fclose(fptr);
}

void fix()
{
	int entry;
	float amount;
	
	printf("Entry to fix (entry number): ");
	scanf("%d", &entry);
	printf("Correct amount: ");
	scanf("%f", &amount);
	
	FILE *fptr = fopen("expenses.txt", "rb+");
	fseek(fptr, ((entry - 1) * 23) + 13, SEEK_SET);
	fprintf(fptr, "%9.2f", amount);
	fclose(fptr);
}
