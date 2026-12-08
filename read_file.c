/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mydubov <mydubov@student.42warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 05:25:27 by mydubov           #+#    #+#             */
/*   Updated: 2026/12/08 05:25:27 by mydubov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>


typedef struct s_map_data
{
    int row_count;
    size_t row_length;
    size_t start_index;
    char empty;
    char obstacle;
    char square;
    char **grid;
} t_map_data;

int is_digit (char c)
{
    if ('0' <= c && c <= '9')
    {
        return 1;
    }
    return 0;
}

int is_printable(char c)
{
    if (31 < c && c < 127)
    {
        return 1;
    }
    return 0;
}
// call get_header first to get the start index
int get_row_length(char *str, size_t len, t_map_data *map)
{
    size_t i;

    i = 0;
    while ((len - map->start_index) > i && str[map->start_index + i] != '\n')
    {
        i++;
    }
    if (i == len || i == 0)
        return 0;
    map->row_length = i;
    return 1;
}

int get_header(char *str, size_t len, t_map_data *map)
{
    int was_seen[256] = {0};
    size_t i;
    size_t j;
    int number_of_rows = 0;
    i = 0;
    j = 0;
    while (i < len && str[i] != '\n')
    {
        i++;
    }
    if (i == len || i < 4)
        return 0;
    map->start_index = i + 1;
    i--;
    if (!is_printable(str[i - 2]) || !is_printable(str[i - 1]) || !is_printable(str[i]))
        return 0;
    if (str[i - 2] == str[i - 1] || str[i - 1] ==  str[i] || str[i - 2] == str[i])
        return 0;
    map->square = str[i];
    i--;
    map->obstacle = str[i];
    i--;
    map->empty = str[i];
    i--;
    while (j <= i)
    {
        if ((is_digit(str[j]) && number_of_rows <= ((int)(((unsigned int) - 1) >> 1) - (str[j] - '0')) / 10))
        {
            number_of_rows = (number_of_rows * 10) + (str[j] - '0');
            j++;
        }
        else
        {
            return 0;
        }
    }
    if (number_of_rows == 0)
        return 0;
    map->row_count = number_of_rows;
    return 1;
}

char* read_file (char *file_name, size_t *out_len)
{
    *out_len = 0;
    size_t i;
    size_t len;
    char buffer[4096];
    size_t cap = 16384;
    ssize_t n;
    int file = open(file_name, O_RDONLY);
    if (file == -1)
        return NULL;
    
    char *str = malloc (cap);
    char *copy;

    i = 0;
    len = 0;
    if (str == NULL)
    {
        close(file);
        return NULL;
    }
    n = read(file, buffer, sizeof(buffer));
    if (n < 0)
    {
        write(1, "Error\n", 6);
        free(str);
        close(file);
        return NULL;
    }
    if (n == 0)
    {
        free(str);
        close(file);
        return NULL;
    }
    while (n > 0)
    {
        i = 0;
        if ((size_t)n > cap - len - 1)
        {
            if (cap > (((size_t)- 1) / 2))
            {
                free(str);
                close(file);
                return NULL;
            }
            cap *= 2;
            copy = malloc(cap);
            if (copy == NULL)
            {
                free(str);
                close(file);
                return NULL;
            }
            while (i < len)
            {
                copy[i] = str[i];
                i++;
            }
            i = 0;
            free(str);
            str = copy;
            copy = NULL;
        }
        while ((ssize_t) i < n)
        {
            str[len] = buffer[i];
            len++;
            i++;
        }
        n = read(file, buffer, sizeof(buffer));

    }
    if (n < 0)
    {
        free(str);
        close(file);
        return NULL;
    }
    str[len] = '\0';
    close(file);
    *out_len = len;
    return str;
}

