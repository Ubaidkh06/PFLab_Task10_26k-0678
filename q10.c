#include <stdio.h>
#include <string.h>
#include <ctype.h>

void compress(char s[], int i, int count, char out[], int j);
void expand(char out[], char in[]);

int main(void)
{
	char s[100];
	char out[100];
	printf("Orignial: ");
	scanf("%s", s);

	int i = 0;
	int j = 0;
	int count;
	
	while (i < strlen(s))
	{
		count = countRepeat(s, i);
		
		compress(s, i, count, out, j);
		i = i + count;
		j += 2;
	}
	printf("compressed: %s\n", out);
	
	char in[100];
	expand(out, in);
	printf("Expanded: %s\n", in);
	printf("Match: ");
	if (strcmp(s, in) == 0)
	{
		printf("Yes\n");
	}
	else
	{
		printf("No");
	}
}

void compress(char s[], int i, int count, char out[], int j)
{
	out[j] = s[i];
	out[j + 1] = '0' + count ;
}


void expand(char out[], char in[])
{
	int i, j;
	int k = 0;
	int count;
	for (i = 0; i < strlen(out); i += 2)
	{
		count = out[i + 1] - '0';
		for (j = k; j < k + count; j++)
		{
			in[j] = out[i];
		}
		k += count;
	}
}

















int countRepeat(char s[], int i)
{
	int j;
	int count = 0;
	for (j = i; j < strlen(s); j++)
	{
		if (s[i] == s[j])
		{
			count++;
		}
		else
		{
			return count;
		}
	}
	return count;
}
