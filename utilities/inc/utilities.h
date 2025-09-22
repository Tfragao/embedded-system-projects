/**
 * @file utilities.h
 * @brief Helper string manipulation functions, implemented without standard libraries.
 * 
 * Contains function declarations for converting strings to upper/lowercase,
 * string comparison, and related utilities.
 *
 * @author Taison Nhanga Fragao
 * @date 2025-09-22
 */
#ifndef UTILITIES_H
#define UTILITIES_H

/**
* @brief : utility function to convert hex value to positive integer
* @param[in]  const char *hex
* @return unsigned long
*
*/
unsigned long hex_to_unsig_int(const char*);

/**
* @brief : utility function to convert hex value to positive or negative integer
* @param[in] const char *hex
* @return int 
*
*/
int hexstr_to_int(const char*);

/**
* @brief : utility function to convert decimal value to hexadecimal
* @param[in]  int
* @param[out]  char * hexstr : writes in the char *hexstr the 2's complement reperesentation of the int value passed
*/
void dec_to_hex(int, char*);

/**
* @brief : utility function to compute the length of a string
* @param[in] const char*
* @return unsigned int
*
*/
unsigned int str_len(const char*);

/**
* @brief : utility function used to copy a string from src to dest
* @param[in] char *
* @param[out] char * : copies src to dest
*
*/
void str_cpy(char *, const char*);

/**
* @brief : utility function used to compare two strings
* @param[in] const char *
* @param[in] const char *
* @return int
*   0 : strings are equal
*   1: strings are different
*/
int str_cmp(const char*, const char*);

/**
* @brief : utility function used to compare two strings lexicographically (which string is greater/less)
* @param[in] const char *
* @param[in] const char *
* @return int
*    < 0 if string1 < string2
*    0 if equal
*    > 0 if string1 > string2
*/
int str_cmp_lex(const char*, const char*);

/**
* @brief : utility function used to convert a lower case string to uppercase 
*          It also cleans every special character, like if you pass:  
*                    input: ?Ana,
*                    output: ANA
* @param[in] char* 
* @param[out] char* : writes the modified string in buf 
*/
void my_toupper_clean(const char*, char*);

/**
* @brief : utility function used to convert a upper case string to lower case
*          It also cleans every special character, like if you pass:  
*                    input: ?Ana,
*                    output: ana
* @param[in] char 
*@param[out] char : writes the modified string in buf 
*/
void my_tolower_clean(const char *str, char *buf);

/**
* @brief : driver function to test utilities function functionality
* @param[in] void
*
*/
void driver_test(void);

#endif //UTILITIES_H