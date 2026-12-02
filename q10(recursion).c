#include <stdio.h>
#include <ctype.h>


int countRepeat(char s[], int i);
void compress(char s[], int i, char out[], int j);
void expand(char in[], int i, char out[], int j);


int main(void)
{
	int i = 0;
	int j = 0;
	char s[100];
	char out[100];
	char in[100];
	
	printf("Orignial: ");
	scanf("%s", s);

	
	compress(s, i, out, j);
	printf("compressed: %s\n", out);
	
	expand(in, i, out, j);
	printf("expandeded: %s\n", in);
	
	printf("Match: ");
	if (strcmp(in, s) == 0)
	{
		printf("Yes");
	}
	else
	{
		printf("No");
	}
	
}


compress(char s[], int i, char out[], int j)
{
	int count;
	if (s[i] == '\0')
	{
		out[j] = '\0';
		return;
	}
	else
	{
		out[j] = s[i];
		count = countRepeat(s, i);
		out[j + 1] = '0' + count;
		i += count;
		j += 2;
		compress(s, i, out, j);
	}
}


countRepeat(char s[], int i)
{
	if (s[i + 1] != s[i])
	{
		return 1;
	}
	else
	{
		return 1 + countRepeat(s, i + 1);
	}
}



void expand(char in[], int i, char out[], int j)
{
	int k;
	if (out[j] == '\0')
	{
		in[i] = '\0';
		return;
	}
	else
	{
		int count = out[j + 1] - '0'; 
		
		for (k = 0; k < count; k++)
		{
			in[i + k] = out[j];
		}
		expand(in, i + count, out, j + 2);
	}
	return;
}

