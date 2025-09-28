#include <stdio.h>
#include <stdint.h>
#include <string.h>


void oct_to_bin(const char *oct, char *out)
{
	//converting octal string into binary version
	int pos = 0;
	while(*oct)
	{
		int octal_digit = *oct - '0';
		out[pos++] = (octal_digit >> 2) & 1 ? '1' : '0';
		out[pos++] = (octal_digit >> 1) & 1 ? '1' : '0';
		out[pos++] = (octal_digit >> 0) & 1 ? '1' : '0';
		oct++;
	}
	out[pos]='\0';
	return;
}

void oct_to_hex(const char *oct, char *out)
{
	char buffer[100];
	oct_to_bin(oct, buffer);
	int binlen = strlen(buffer);
	int pos = 0;
	
	//find out if binary is divisible by 4
	int remainder = binlen % 4;
	int padding = (remainder == 0) ? 0 : (4 - remainder);
	
	//start looping at negative padding value to make our binary divisible by 4
	for(int index = -padding; index < binlen; index += 4)
	{
		int value = 0;
		
		//get a grouping of 4 bits so we can convert to hex
		for(int offset = 0; offset < 4; offset++)
		{
			char bit_char;
			//if we are in a negative value we need to add padding 0s
			if(index + offset < 0)
			{
				bit_char = '0';
			}
			else
			{
				bit_char = buffer[index + offset];
			}
			
			value = (value << 1) | (bit_char == '1');
		}
		
		//if our first 4 bits are all 0s and the result isn't 0 skip
		if(pos == 0 && value == 0 && (index + 4) < binlen)
		{
			continue;
		}
		
		//convert bits to hex and store in output buffer
		if(value < 10)
		{
			out[pos++] = '0' + value;
		}
		else
		{
			out[pos++] = 'A' + (value - 10);
		}
	}
	
	//correctly end output buffer and return;
	out[pos] = '\0';
	return;
}

void hex_to_bin(const char *hex, char *out)
{
	int pos = 0;
	while(*hex)
	{
		char c = *hex;
		int value;
		
		//take into account both upper and lower case cases
		if(c >= '0' && c <= '9')
		{
			value = c - '0';
		}
		else if (c >= 'A' && c <= 'F')
		{
			value = 10 + (c - 'A');
		}
		else if (c >= 'a' && c <= 'f')
		{
			value = 10 + (c - 'a');
		}
		
		out[pos++] = (value & 8) ? '1' : '0';
		out[pos++] = (value & 4) ? '1' : '0';
		out[pos++] = (value & 2) ? '1' : '0';
		out[pos++] = (value & 1) ? '1' : '0';
		
		hex++;
	}
	out[pos] = '\0';
	return;
}
void to_sign_magnitude(int x, char *out)
{
	out[0] = (x < 0) ? '1' : '0';
	
	uint32_t mag;
	if(x < 0)
	{
		//if negative take the absolute value through casting
		mag = (uint32_t)(-(int64_t)x);
	}
	else
	{
		mag = (uint32_t)x;
	}
	
	//write the magnitude bits to ouput string
	for(int i = 30; i >= 0; --i)
	{
		out[31 - i] = (mag & (1u << i)) ? '1' : '0';
	}
	
	out[32] = '\0';
	
	return;
}
void to_ones_complement(int x, char *out)
{
	uint32_t result;
	if(x >= 0)
	{
		result = (uint32_t)x;
	}
	else
	{
		//if negative take magnitude and flip bits
		uint32_t mag = (uint32_t)(-(int64_t)x);
		result = ~mag;
	}
	
	//convert the complement value into a binary string
	for(int i = 31; i >= 0; --i)
	{
		out[31-i] = (result & (1u << i)) ? '1' : '0';
	}
	return;
}
void to_twos_complement(int x, char *out)
{
	//iterate through all 32 bits
	for (int i = 31; i >= 0; --i)
	{
		//for each bit check if it is using a mask
		out[31 - i] = ((uint32_t)x & (1u << i)) ? '1' : '0';
	}
	out[32] = '\0';
	return;
}