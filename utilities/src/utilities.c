/**
 * @file utilities.c
 * @brief Helper string manipulation function implementations.
 *
 * Implements functions for string case conversion and comparison
 * without standard libraries.
 *
 * @author Taison Nhanga Fragao
 * @date 2025-09-22
 */

#include "../inc/utilities.h"

#define SAFE_UPPER_BOUND 18 //the maximum hex representation needs 16 digits (ffffffffffffffff). 
                            // If using for smaller types (like unsigned int), even 9 is usually enough (ffffffff, 8 digits).
                            // 1 hex value = 4 bits. For a 32 bit system -> 32 bits / 4 = 8 hex digits + 1 (for null terminator) = 9 hex digits
                            //                       For a 64 bit system -> 64 bits / 4 = 16 hex digits + 1 (for null terminator) = 17 hex digits

/**
* @brief : utility function to convert hex value to positive integer
* @param[in]  const char *hex
* @return unsigned long
*
*/
unsigned long hex_to_unsig_int(const char *hex)
{
    unsigned long result = 0;
    int i = 0;
    char ch;
    while (hex[i] != '\0') {
        result <<= 4;
        ch = hex[i];
        if (ch >= '0' && ch <= '9') result += (ch - '0');
        else if (ch >= 'A' && ch <= 'F') result += (ch - 'A') + 10;
        else if (ch >= 'a' && ch <= 'f') result += (ch - 'a') + 10;
        else break;
        i++;
    }
    return result; 
}

/**
* @brief : utility function to convert hex value to positive or negative integer
* @param[in] const char *hex
* @return int 
*
*/
int hexstr_to_int(const char *hex)
{
    int result = 0, sign = 1, i = 0;

    if (hex[0] == '-') {
        sign = -1;
        i++;
    }
    char ch;
    while ((ch = hex[i]) != '\0') {
        result <<= 4;
        if (ch >= '0' && ch <= '9') result += (ch - '0');
        else if (ch >= 'A' && ch <= 'F') result += (ch - 'A') + 10;
        else if (ch >= 'a' && ch <= 'f') result += (ch - 'a') + 10;
        else break;  //TODO:  handle invalid character properly
        i++;
    }
    return sign * result;
}

/**
* @brief : utility function to convert decimal value to hexadecimal
* @param[in]  int
* @param[out]  char * hexstr : writes in the char *hexstr the 2's complement reperesentation of the int value passed
* @note:  Here is important to understand Integer vs decimal (flooting-point) division
*   The main difference between integer division and decimal (floating-point) division 
*   is that integer division discards the fractional part and only returns the whole number (quotient), while decimal division includes the fractional part in the result.
*   For example: 
    (integer division) : 15 / 16 = 0 remainder 15
    (decimal division) : 15 / 16 = 0.9375 remainder 0
* Base conversion uses Integer division.
*/
void dec_to_hex(int value, char *hexstr)
{
    unsigned int n;
    int i = 0, j = 0, rem = 0;
    char temp[SAFE_UPPER_BOUND];
   
    if (value == 0) {
        hexstr[i++] = '0';
    } else {  
        // cast to unsigned to get the two's complement bit pattern
        n = (unsigned int)value;
        while (n > 0) {
            rem  = n % 16;
            if (rem < 10) temp[j++] = rem + '0';
            else temp[j++] = rem - 10 + 'A';
            n /= 16;
        }
        //reverse to correct the order
        while (j > 0) hexstr[i++] = temp[--j];
    }
    hexstr[i] = '\0';
}

/**
* @brief : utility function to compute the length of a string
* @param[in] const char*
* @return unsigned int
*
*/
unsigned int str_len(const char *str)
{
    int len = 0;
    while (str[len] != '\0') len++;
    return len;
}

/**
* @brief : utility function used to copy a string from src to dest
* @param[in] char *
* @param[out] char * : copies src to dest
*
*/
void str_cpy(char *dest, const char *src)
{
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

/**
* @brief : utility function used to compare two strings
* @param[in] const char *
* @param[in] const char *
* @return int
*   0 : strings are equal
*   1: strings are different
*/
int str_cmp(const char *str1, const char *str2)
{
    while (*str1 != '\0' && *str2 != '\0') {
        if (*str1 != *str2) return 1;
        str1++;
        str2++;
    }
    return (*str1 != *str2);
}

/**
* @brief : utility function used to compare two strings lexicographically (which string is greater/less)
* @param[in] const char *
* @param[in] const char *
* @return int
*    < 0 if string1 < string2
*    0 if equal
*    > 0 if string1 > string2
*
* Lexicographical (dictionary) order compares letters left-to-right.
* As soon as you find a difference, you don’t need to look further.
* If you reach the end of one string, the longer string is "greater".
*/
int str_cmp_lex(const char *str1, const char *str2)
{
    while (*str1 && (*str1 == *str2)) {  //(*str1 == *str2) : This basically means the moment it is different stop looping, because we already know that one is greater/less than other
        str1++;
        str2++;
    }
    return (unsigned char)*str1 - (unsigned char)*str2; // Even though both characters are promoted to unsigned char before the subtraction, the result
                                                        //can be negative if the first character is lexicographically less than the second.
}

/**
* @brief : utility function used to convert a lower case string to uppercase 
*          It also cleans every special character, like if you pass:  
*                    input: ?Ana,
*                    output: ANA
* @param[in] char* 
* @param[out] char* : writes the modified string in buf 
*/
void my_toupper_clean(const char *str, char *buf)
{
    int i = 0, j = 0;
    while (str[i] != '\0') {
        char ch = str[i];
        if ((ch == ' ' || ch == '\t') || (ch >= 'A' && ch <= 'Z')) {
            buf[j++] = ch;
        }
        else if (ch >= 'a' && ch <= 'z') {
            buf[j++] = ch - 'a' + 'A';
        } 
        i++;
    }
    buf[j] = '\0';
}

/**
* @brief : utility function used to convert a upper case string to lower case
*          It also cleans every special character, like if you pass:  
*                    input: ?Ana,
*                    output: ana
* @param[in] char 
*@param[out] char : writes the modified string in buf 
*/
void my_tolower_clean(const char *str, char *buf)
{
    int i = 0, j = 0;
    while (str[i] != '\0') {
        char ch = str[i];
        if ((ch == ' ' || ch == '\t') || (ch >= 'a' && ch <= 'z')) {
            buf[j++] = ch;
        }
        else if (ch >= 'A' && ch <= 'Z') {
            buf[j++] = ch - 'A' + 'a';
        } 
        i++;
    }
    buf[j] = '\0';
}
/**
 * @brief: entry point for the application
 * @param[in] : void
*/
int main()
{
	/*Here you can test if the functions above are properly implemented */
	return 0;
}
