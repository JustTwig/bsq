/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   solver.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mydubov <mydubov@student.42warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 07:04:43 by mydubov           #+#    #+#             */
/*   Updated: 2026/12/09 07:04:43 by mydubov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

void	calc_row(t_map_data *map, t_rows *rows, int i, t_coordinate *biggest)
{
	size_t	j;
	int		*cur;
	int		*prev;

	j = 0;
	cur = rows->cur;
	prev = rows->prev;
	while (j < map->row_length)
	{
		if (map->grid[i][j] == map->obstacle)
			rows->cur[j] = 0;
		else if (i == 0 || j == 0)
			rows->cur[j] = 1;
		else
			rows->cur[j] = min(cur[j - 1], prev[j - 1], prev[j]) + 1;
		if (rows->cur[j] > biggest->size)
		{
			biggest->row = i;
			biggest->column = j;
			biggest->size = rows->cur[j];
		}
		j++;
	}
}

int	find_the_biggest_square(t_map_data *map)
{
	int				i;
	t_rows			two_rows;
	t_coordinate	biggest;

	biggest.size = 0;
	i = 0;
	two_rows.cur = allocate_row(map);
	two_rows.prev = allocate_row(map);
	if (two_rows.prev == NULL || two_rows.cur == NULL)
	{
		free(two_rows.prev);
		free(two_rows.cur);
		return (0);
	}
	while (i < map->row_count)
	{
		calc_row(map, &two_rows, i, &biggest);
		swap_rows(&two_rows);
		i++;
	}
	if (biggest.size > 0)
		add_square_to_map(map, biggest.row, biggest.column, biggest.size);
	free(two_rows.prev);
	free(two_rows.cur);
	return (1);
}
