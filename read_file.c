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

int allocate_grid(t_map_data *map)
{
    int i;

    i = 0;
    if ((size_t)map->row_count > ((size_t) - 1) / sizeof(char *))
        return 0;
    map->grid = malloc(sizeof(char *) * map->row_count);
    if (map->grid == NULL)
        return 0;
    while (i < map->row_count)
    {
        map->grid[i] = malloc(sizeof(char) * (map->row_length + 1));
        if (map->grid[i] == NULL)
        {
            i--;
            while (i >= 0)
            {
                free(map->grid[i]);
                i--;
            }
            free(map->grid);
            map->grid = NULL;
            return 0;
        }
        i++;
    }
    return 1;
}

void populate_grid(char *str, t_map_data *map)
{
    int row;
    size_t column;
    size_t i;


    row = 0;
    column = 0;
    i = map->start_index;
    while (row < map->row_count)
    {
        while (column < map->row_length)
        {
            map->grid[row][column] = str[i];
            i++;
            column++;
        }
        map->grid[row][column] = '\0';
        i++;
        row++;
        column = 0;
    }
}

void free_grid(t_map_data *map)
{
    int last_row;
    if (map->grid == NULL)
        return ;
    last_row = map->row_count - 1;
    while (last_row >= 0)
    {
        free(map->grid[last_row]);
        last_row--;
    }
    free (map->grid);
    map->grid = NULL;
}

void print_grid(t_map_data *map)
{
    int row;

    row = 0;
    while (row < map->row_count) 
    {
        write(1, map->grid[row], map->row_length);
        write(1, "\n", 1);
        row++;
    }
}
// call get_header first to get the start index
int get_row_length(char *str, size_t len, t_map_data *map)
{
    size_t i;

    i = 0;
    while (i < len - map->start_index && str[map->start_index + i] != '\n')
    {
        i++;
    }
    if ((len - map->start_index) == i || i == 0)
        return 0;
    map->row_length = i;
    return 1;
}

int validate_map(char *str, size_t len, t_map_data *map)
{
    size_t i;
    size_t columns;
    int total_rows;

    i = map->start_index;
    columns = 0;
    total_rows = 0;
    while (i < len)
    {
        if (total_rows >= map->row_count)
            return 0;

        if (str[i] == '\n')
        {
            if (columns != map->row_length)
                return 0;
            total_rows++;
            columns = 0;
        }
        else if (str[i] == map->empty || str[i] == map->obstacle)
        {
            if (columns >= map->row_length)
                return 0;
            columns++;
        }
        else
            return 0;
        i++;
    }
    if (total_rows == map->row_count && columns == 0)
        return 1;
    return 0;
}
int get_header(char *str, size_t len, t_map_data *map)
{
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

char* read_open_data (int file, size_t *out_len)
{

    *out_len = 0;
    size_t i;
    size_t len;
    char buffer[4096];
    size_t cap = 16384;
    ssize_t n;
    if (file == -1)
        return NULL;
    
    char *str = malloc (cap);
    char *copy;

    i = 0;
    len = 0;
    if (str == NULL)
    {
        return NULL;
    }
    n = read(file, buffer, sizeof(buffer));
    if (n <= 0)
    {
        free(str);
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
                return NULL;
            }
            cap *= 2;
            copy = malloc(cap);
            if (copy == NULL)
            {
                free(str);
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
        return NULL;
    }
    str[len] = '\0';
    *out_len = len;
    return str;
}

int file_oprations_fully_complete(char *str, size_t len, t_map_data *map)
{
        if (!get_header(str, len, map) || !get_row_length(str, len, map))
        {
            free(str);
            return 0;
        }
        if (!validate_map(str, len, map) || !allocate_grid(map))
        {
            free(str);
            return 0;
        }
        return 1;
}
int process_fd(int file)
{
    char *str;
    size_t len;
    t_map_data map;
    
    map.grid = NULL;
    str = read_open_data(file, &len);
    if (str == NULL)
        return 0;


    if (!file_oprations_fully_complete(str, len, &map))
        return 0;
    populate_grid(str, &map);
    free(str);
    print_grid(&map);
    free_grid(&map);
    return 1;
}

int process_one_file (char *file_name)
{
    int file;
    int status;

    file = open(file_name, O_RDONLY);
    if (file == -1)
        return 0;
    status = process_fd(file);
    close (file);
    return status;

}

int main (int argc, char *argv[])
{
    int i;

    i = 1;
    if (argc == 1)
    {
        if(!process_fd(0))
            write(1, "map error\n", 10);
    }
    else
    {
        while (i < argc)
        {
            if(!process_one_file(argv[i]))
                write(1, "map error\n", 10);
            if (argc > 2)
                write(1, "\n", 1);
            i++;
        }
    }
    return 0;
}

