/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   solver_helpers.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mydubov <mydubov@student.42warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 08:13:09 by mydubov           #+#    #+#             */
/*   Updated: 2026/12/09 08:13:09 by mydubov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

int	min(int first, int second, int third)
{
	if (first <= second && first <= third)
	{
		return (first);
	}
	if (second <= third)
	{
		return (second);
	}
	return (third);
}

void	add_square_to_map(t_map_data *map, int row, size_t column, int size)
{
	int		i;
	size_t	j;

	if (size == 0)
		return ;
	i = row + 1 - size;
	j = column + 1 - size;
	while (i <= row)
	{
		j = column + 1 - size;
		while (j <= column)
		{
			map->grid[i][j] = map->square;
			j++;
		}
		i++;
	}
}

void	swap_rows(t_rows *rows)
{
	int	*temp;

	temp = rows->prev;
	rows->prev = rows->cur;
	rows->cur = temp;
}

int	*allocate_row(t_map_data *map)
{
	int	*row;

	if (map->row_length > ((size_t)-1) / sizeof(int))
		return (NULL);
	row = malloc(sizeof(int) * (map->row_length));
	if (row == NULL)
		return (NULL);
	return (row);
}
