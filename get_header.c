/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_header.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mydubov <mydubov@student.42warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 04:09:12 by mydubov           #+#    #+#             */
/*   Updated: 2026/12/09 05:55:50 by mydubov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

int	get_row_count(char *str, size_t *i, size_t *j, int *number_of_rows)
{
	int	max_int;
	int	digit;

	max_int = (int)(((unsigned int)-1) >> 1);
	while (*j <= *i)
	{
		if (!is_digit(str[*j]))
			return (0);
		digit = (str[*j] - '0');
		if ((*number_of_rows <= (max_int - digit) / 10))
		{
			*number_of_rows = (*number_of_rows * 10) + digit;
			(*j)++;
		}
		else
		{
			return (0);
		}
	}
	return (1);
}

int	get_symbols(t_map_data *map, char *str, size_t *i)
{
	(*i)--;
	map->square = str[(*i)];
	(*i)--;
	if (!is_printable(map->square))
		return (0);
	map->obstacle = str[(*i)];
	(*i)--;
	if (!is_printable(map->obstacle))
		return (0);
	map->empty = str[(*i)];
	(*i)--;
	if (!is_printable(map->empty))
		return (0);
	if (map->empty == map->obstacle || map->obstacle == map->square)
		return (0);
	if (map->square == map->empty)
		return (0);
	return (1);
}

int	get_header(char *str, size_t len, t_map_data *map)
{
	size_t	i;
	size_t	j;
	int		number_of_rows;

	number_of_rows = 0;
	i = 0;
	j = 0;
	while (i < len && str[i] != '\n')
	{
		i++;
	}
	if (i == len || i < 4)
		return (0);
	map->start_index = i + 1;
	if (!get_symbols(map, str, &i))
		return (0);
	if (!get_row_count(str, &i, &j, &number_of_rows))
		return (0);
	if (number_of_rows == 0)
		return (0);
	map->row_count = number_of_rows;
	return (1);
}
