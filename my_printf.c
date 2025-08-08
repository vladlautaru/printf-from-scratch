#include "my_printf.h"

#include <stdarg.h>

#if defined(_WIN64) || defined(_WIN32)
#include <io.h>
#endif

/**
 * FUNCTION DECLARATIONS
 */

/**
 * Helper C functions written from scratch.
 */
int my_putchar(int c);
my_size_t my_strlen(const char* s);
void my_strupr(char* s);

/**
 * To string conversion functions written from scratch.
 */
void my_itoa(int i, char* string, int base);
void my_utoa(unsigned int i, char* string, int base);

/**
 * FUNCTION DEFINITIONS
 */

/**
 * The whole fucking point of this project.
 */
int my_printf(const char* format, ...)
{
    int num_bytes_printed = 0;
    va_list args;

    va_start(args, format);

    while (*format) 
    {
        if (*format == '%') 
        {
            format++;

            char num_to_string[64];
            switch(*format)
            {
                case '%':
                    my_putchar('%');
                    num_bytes_printed++;
                    break;
                case 'c':
                    char c = (char) va_arg(args, int);
                    my_putchar(c);
                    num_bytes_printed++;
                    break;
                case 's':
                    char* s = (char*) va_arg(args, char*);
                    while (*s)
                    {
                        my_putchar(*s++);
                        num_bytes_printed++;
                    }
                    break;
                case 'd': 
                    int i = (int) va_arg(args, int);                           
                    my_itoa(i, num_to_string, 10);
                    _write(STDOUT_FD, num_to_string, my_strlen(num_to_string));
                    num_bytes_printed += my_strlen(num_to_string);
                    break;
                case 'u':
                    unsigned int u = (unsigned int) va_arg(args, int);                             
                    my_utoa(u, num_to_string, 10);
                    _write(STDOUT_FD, num_to_string, my_strlen(num_to_string));
                    num_bytes_printed += my_strlen(num_to_string);
                    break;
                case 'o':
                    unsigned int o = (unsigned int) va_arg(args, int);                             
                    my_utoa(o, num_to_string, 8);
                    _write(STDOUT_FD, num_to_string, my_strlen(num_to_string));
                    num_bytes_printed += my_strlen(num_to_string);
                    break;
                case 'x':
                    unsigned int x = (unsigned int) va_arg(args, int);                             
                    my_utoa(x, num_to_string, 16);
                    _write(STDOUT_FD, num_to_string, my_strlen(num_to_string));
                    num_bytes_printed += my_strlen(num_to_string);
                    break;
                case 'X':
                    unsigned int X = (unsigned int) va_arg(args, int);                             
                    my_utoa(X, num_to_string, 16);
                    my_strupr(num_to_string);
                    _write(STDOUT_FD, num_to_string, my_strlen(num_to_string));
                    num_bytes_printed += my_strlen(num_to_string);
                    break;
            }
        } 
        else 
        {
            my_putchar(*format);
            num_bytes_printed++;
        }

        format++;
    }

    va_end(args);

    return num_bytes_printed;
}

/**
 * Helper C functions written from scratch.
 */
int my_putchar(int c)
{
    _write(STDOUT_FD, &c, 1);
    return c;
}

my_size_t my_strlen(const char *s)
{
    my_size_t len = 0;

    while (s[len]) 
    {
        len++;
    }

    return len;
}

void my_strupr(char *s)
{
    while (*s)
    {
        if (*s >= 'a' && *s <= 'z')
        {
            *s += 'A' - 'a';
        }
        s++;
    }
}

/**
 * Integer to string conversion functions written from scratch.
 */
void my_itoa(int i, char* ascii, int base)
{
    int idx = 0;
    int start = 0, end;
    char temp = 0;
    my_bool minus = false;

    if (i == 0)
    {
        ascii[0] = '0';
        ascii[1] = '\0';
        return ;
    }

    if (i < 0)
    {
        i = -i;
        if (base == 10)
        {
            minus = true;
        }
    }

    int remainder = 0;
    char digit = 0;
    while (i)
    {
        remainder = i % base;

        if (remainder < 10)
        {
            digit = '0' + remainder;
        }
        else
        {
            digit = 'a' + remainder - 10;
        }

        ascii[idx++] = digit;
        
        i /= base;
    }

    if (minus)
    {
        ascii[idx++] = '-';
    }

    ascii[idx] = '\0';

    end = idx - 1;
    while (start < end)
    {
        temp = ascii[start];
        ascii[start] = ascii[end];
        ascii[end] = temp;
        start++;
        end--;
    }
}

void my_utoa(unsigned int u, char* ascii, int base)
{
    int idx = 0;
    int start = 0, end;
    char temp = 0;

    if (u == 0)
    {
        ascii[0] = '0';
        ascii[1] = '\0';
        return ;
    }

    int remainder = 0;
    char digit = 0;
    while (u)
    {
        remainder = u % base;

        if (remainder < 10)
        {
            digit = '0' + remainder;
        }
        else
        {
            digit = 'a' + remainder - 10;
        }

        ascii[idx++] = digit;
        
        u /= base;
    }

    ascii[idx] = '\0';

    end = idx - 1;
    while (start < end)
    {
        temp = ascii[start];
        ascii[start] = ascii[end];
        ascii[end] = temp;
        start++;
        end--;
    }
}
