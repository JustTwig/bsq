/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_data_getting.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mydubov <mydubov@student.42warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 03:23:25 by mydubov           #+#    #+#             */
/*   Updated: 2026/12/09 03:23:25 by mydubov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

int	get_row_length(char *str, size_t len, t_map_data *map)
{
	size_t	i;

	i = 0;
	while (i < len - map->start_index && str[map->start_index + i] != '\n')
	{
		i++;
	}
	if ((len - map->start_index) == i || i == 0)
		return (0);
	map->row_length = i;
	return (1);
}

int	validate_char(char *str, size_t i, t_map_data *map, size_t *columns)
{
	if (str[i] == map->empty || str[i] == map->obstacle)
	{
		if (*columns >= map->row_length)
		{
			return (0);
		}
		(*columns)++;
		return (1);
	}
	return (0);
}

int	validate_map(char *str, size_t len, t_map_data *map)
{
	size_t	i;
	size_t	columns;
	int		total_rows;

	i = map->start_index;
	columns = 0;
	total_rows = 0;
	while (i < len)
	{
		if (total_rows >= map->row_count)
			return (0);
		if (str[i] == '\n')
		{
			if (columns != map->row_length)
				return (0);
			total_rows++;
			columns = 0;
		}
		else if (!validate_char(str, i, map, &columns))
			return (0);
		i++;
	}
	return (total_rows == map->row_count && columns == 0);
}
