/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bsq.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mydubov <mydubov@student.42warsaw.pl>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 03:24:46 by mydubov           #+#    #+#             */
/*   Updated: 2026/12/09 03:24:46 by mydubov          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BSQ_H
# define BSQ_H
# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_map_data
{
	int		row_count;
	size_t	row_length;
	size_t	start_index;
	char	empty;
	char	obstacle;
	char	square;
	char	**grid;
}	t_map_data;

typedef struct s_coordinate
{
	int		row;
	size_t	column;
	int		size;
}	t_coordinate;

typedef struct s_solution_rows
{
	int	*prev;
	int	*cur;
}	t_rows;

int		is_digit(char c);
int		is_printable(char c);
void	free_partial_grid(t_map_data *map, int allocated_rows);
int		allocate_grid(t_map_data *map);
void	populate_grid(char *str, t_map_data *map);
void	free_grid(t_map_data *map);
void	print_grid(t_map_data *map);
int		get_row_length(char *str, size_t len, t_map_data *map);
int		validate_char(char *str, size_t i, t_map_data *map, size_t *columns);
int		validate_map(char *str, size_t len, t_map_data *map);
int		get_row_count(char *str, size_t *i, size_t *j, int *number_of_rows);
int		get_symbols(t_map_data *map, char *str, size_t *i);
int		get_header(char *str, size_t len, t_map_data *map);
int		grow_buffer(char **str, size_t len, size_t *cap);
void	append_from_buffer(char *str, char *buffer, size_t *len, ssize_t n);
int		read_chunks(int file, char **str, size_t *len, size_t *cap);
char	*read_open_data(int file, size_t *out_len);
int		file_operations_fully_complete(char *str, size_t len, t_map_data *map);
int		process_fd(int file);
int		process_one_file(char *file_name);
int		min(int first, int second, int third);
void	add_square_to_map(t_map_data *map, int row, size_t column, int size);
void	swap_rows(t_rows *rows);
int		*allocate_row(t_map_data *map);
void	calc_row(t_map_data *map, t_rows *rows, int i, t_coordinate *biggest);
int		find_the_biggest_square(t_map_data *map);

#endif