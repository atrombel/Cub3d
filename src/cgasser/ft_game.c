/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_game.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgasser <cgasser@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/05 14:43:41 by cgasser           #+#    #+#             */
/*   Updated: 2026/12/21 14:22:04 by cgasser          ###   ####lausanne.ch   */
/*                                                                            */
/* ************************************************************************** */

#include "cgasser.h"
#include <time.h>

int	ft_game(t_data *data)
{
	if (ft_game_init(data))
		return (1);
	mlx_mouse_hide(data->display.mlx_ptr, data->display.win_ptr);
	mlx_mouse_move(data->display.mlx_ptr, data->display.win_ptr,
		WIN_WIDTH / 2, WIN_HEIGHT / 2);
	mlx_hook(data->display.win_ptr, 17, 0L, &ft_destroynotify, data);
	mlx_hook(data->display.win_ptr, 2, 1L << 0, &ft_key_press, data);
	mlx_hook(data->display.win_ptr, 3, 1L << 1, &ft_key_release, data);
	mlx_hook(data->display.win_ptr, 6, 1L << 6, &ft_mouse_move, data);
	mlx_hook(data->display.win_ptr, 9, 1L << 21, &ft_focus_in, data);
	mlx_hook(data->display.win_ptr, 10, 1L << 21, &ft_focus_out, data);
	mlx_loop_hook(data->display.mlx_ptr, &ft_loop_hook, data);
	mlx_loop(data->display.mlx_ptr);
	return (0);
}
