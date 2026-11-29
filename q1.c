#include <stdio.h>

int main(void)
{
	FILE *fptr = fopen("items.txt", "wb");
	fprintf(fptr, "%-4d %-20s %9.2f %5d\n", 1, "Rice", 250.00, 40);
	fprintf(fptr, "%-4d %-20s %9.2f %5d\n", 2, "Sugar", 160.00, 25);
	fprintf(fptr, "%-4d %-20s %9.2f %5d\n", 3, "Milk", 220.00, 30);
	fprintf(fptr, "%-4d %-20s %9.2f %5d\n", 4, "CookingOil", 560.00, 12);
	fprintf(fptr, "%-4d %-20s %9.2f %5d\n", 5, "Tea", 450.00, 18);
	fclose(fptr);
	
	fptr = fopen("items.txt", "rb+");
	
	printf("Enter item number and quantity to add to total, upon entering item no: 0, the totaling will stop\n\n");
	
	int item;
	int quant;
	char itemName[20];
	float itemPrice;
	int stock;
	
	float total = 0;
	

	

	
	do
	{
		printf("Item No: ");
		scanf("%d", &item);
		
		
		if (item > 0 && item < 6)
		{
			printf("	Quantity: ");
			scanf("%d", &quant);
			
			fseek(fptr, ((item - 1) * 42) + 36, SEEK_SET);
			fscanf(fptr, "%d", &stock);

			if (stock - quant >= 0)
			{
				fseek(fptr, ((item - 1) * 42) + 5, SEEK_SET);
				fscanf(fptr, "%s", itemName);
				fscanf(fptr, "%f", &itemPrice);
				printf("%s	%d x %0.2f = %0.2f \n", itemName, quant, itemPrice, quant * itemPrice);
				
				total += (quant * itemPrice);
				stock -= quant;
				
				fseek(fptr, ((item - 1) * 42) + 36, SEEK_SET);
				fprintf(fptr, "%5d", stock);
				fflush(fptr);
			}
			else
			{
				printf("Only %d %s in stock\n", stock, itemName);
			}
		}		
	}
	while (item != 0);
	
	printf("Total bill: %0.2f", total);
	fclose(fptr);
	
}
