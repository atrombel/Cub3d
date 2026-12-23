/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   atrombel.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atrombel <atrombel@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 13:56:00 by atrombel          #+#    #+#             */
/*   Updated: 2026/12/23 16:07:46 by atrombel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ATROMBEL_H
# define ATROMBEL_H

//init
void	ft_init(t_data *data);

//parsing
int		arguments_nbr_check(int argc);
int		parser_main(t_data *data, char *path_to_map, int argc);
int		parser_file_type_check(char *path_to_map);
int		parser_map_open_check(char *path_to_map, t_data *data);
int		parser_identifier_check(t_data *data);
int		id_storage_path(char *current_line, t_data *data, int i, int mode);
int		id_storage_path_utils(char *current_line, t_data *data, int mode);
int		space_newline_skipper(char *current_line, int i);
int		find_next_whitespace(char *current_line, int i);
int		word_check(char *current_line, int i, t_data *data);
int		world_f_check(char *current_line, int i, t_data *data);
int		world_c_check(char *current_line, int i, t_data *data);
int		store_identifier_path(char *current_line, int i, t_data *data, int mode);
bool	if_all_identifier_check(t_data *data);
int		is_next_line_map(char *current_line, t_data *data);
int		color_storage_f(char *current_line, t_data *data, int i);
int		color_storage_c(char *current_line, t_data *data, int i);
int		ft_reverse_strncmp_verif(char *s1, char *s2);


//map storing + parsing map
int		map_storing(char *current_line, t_data *data);
int		map_line_valid_chars_skipper(char *current_line, int i);

//error msg
void	print_error(char *msg);
void	print_error_precise(char *msg1, char *msg2);
int		print_error_return(char *msg, int value);
void	print_error_mode(char *msg, int mode);


// free functions
void	free_id(t_data *data);
void	ft_gnl_flush(int fd);
int		parser_cleanup_error(t_data *data, char *current_line);
void	free_map_save(t_data *data);
void	free_all(t_data *data);

//map parsing
int		parser_map_check(t_data *data);
int		parser_map_player_check(char *line, t_data *data, int y);
void	flood_fill_map(t_data *data, int x, int y, char **map);

//raycasting
int		raycasting_main(t_data* data);
void	raycasting_init(t_data* data);
double	ray_dda(t_ray *ray, t_map *map);
void	rendering_3d(t_data *data, t_img	*texture;);
int		texture_loading(t_data *data);
int		ft_pixel_put(t_img *img, int x, int y, unsigned int color);

#endif
