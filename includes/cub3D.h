/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atrombel <atrombel@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 13:54:50 by atrombel          #+#    #+#             */
/*   Updated: 2026/12/22 15:49:43 by atrombel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <unistd.h>
# include <stdlib.h>
# include <sys/time.h>
# include "libft.h"
# include <stdio.h>
# include <fcntl.h>
# include <stdbool.h>
# include "mlx.h"
# include <math.h>
# include "keycodes.h"
# include "color.h"

# define WIN_WIDTH 1280
# define WIN_HEIGHT 720

# define PLAYER_SPEED 4.0
# define PLAYER_ROT_SPEED 2.0

# define MOUSE_SENSITIVITY 0.00005

# define DIRECTION_LENGTH 100

# define PLAYER_RADIUS 0.125

# define PI 3.141592653589793
# define FOV (PI / 3.0)
# define EPSILON 0.0000000001// Tolerance for floating-point approximations near zero.
# define RAY_COUNT WIN_WIDTH //nbr of raycast should be > 0 and should be the size of the screen width
# define ANGLE_INCREMENT (FOV / (RAY_COUNT - 1))
# define NORTH 0// Ray hits the north-facing wall surface
# define SOUTH 1
# define EAST 2
# define WEST 3

//attention to free les char * liked to " au no ea we so "
// est ce que je dois stocker les fd des path ?
typedef struct s_identifier
{
	char	*no_path;
	bool	no_check_status;
	char	*so_path;
	bool	so_check_status;
	char	*we_path;
	bool	we_check_status;
	char	*ea_path;
	bool	ea_check_status;
	int		f[3];
	int		f_count;
	bool	f_check_status;// a utilsie r comme pour le c eviter et tser les
	int		c[3];
	int		c_count;
	bool	c_check_status;
	int 	floor_color;
	int 	ceiling_color;

} t_identifier;

// line is the nuber of line from line 0 to line x of the mab
typedef struct s_map
{
	int		line;
	char	**map_save;
	int		map_x_max;//starting at 0
	int		map_y_max;//starting at 0
	int		player_x;
	int		player_y;
	int		map_fd;// TO CLOSE
	bool	map_started;
	bool	map_ended;
	bool	ismap_stored;
	bool	player_defined;
	bool	map_flood_valid;

}	t_map;

//mlx image settings
typedef struct s_img
{
	void	*ptr; //img_ptr
	char	*addr; //img_address
	int		bpp; //bits_per_pixel
	int		sl; //size_line
	int		en; //endian
	int		wh; //width
	int		ht; //height
}	t_img;

//display settings
typedef struct s_display
{
	void	*mlx_ptr; //mlx objet ptr
	void	*win_ptr; //window ptr
	t_img	frame;//frame (mlx image pushed to the window)
	int		scale;//scale factor between the map and the frame
	t_img		tex_north; // Loaded north-facing wall texture
	t_img		tex_south; // Loaded south-facing wall texture
	t_img		tex_west;  // Loaded west-facing wall texture
	t_img		tex_east;  // Loaded east-facing wall texture
}	t_display;

//player settings
typedef struct s_player
{
	double	x;//position in x
	double	y;//position in y
	double	angle;//player angle in radian: 0° is east and 90° (pi/2) is south
	double	move_speed;//player speed
	double	rot_speed;//player rotation speed

}	t_player;

//keep in memory which keys are pressed or released (1 = pressed, 0 = released)
typedef struct s_keys
{
	int		w;
	int		a;
	int		s;
	int		d;
	int		left;
	int		right;
	int		esc;
}	t_keys;

typedef struct s_mouse
{
	int	delta_x;
}	t_mouse;

//keep track of time between frame, in second
typedef struct s_time
{
	double	delta_time;
	double	last_time;
}	t_time;

typedef struct s_raycasting
{
	double	delta_h; // distance between two successive horizontal intersection
	double	delta_v; // distance between two successive vertical intersection
	double	distance_h; // player to horizontal interseciton -----
	double	distance_v; // player to vertical interseciton |
	double	x; // player x cordinate
	double	y; // player y cordinate
	double	angle_abs; // ray angle based on the map coordinate system. 0° is east and 90° (pi/2) is south
	double	angle_rel; // ray angle based on field of view, straight in front  of player = 0 | left  of player = -Θ and right = Θ
	int		map_x;// cordinate of the current map square expl player (2.44, 4,55) is map cordinate (2,4)
	int		map_y;
	int		step_x;// Direction of movement along the X-axis
	int		step_y;
	int		hit_side;//side hit by ray north = 0  south = 1 etc
}	t_raycasting;

typedef struct s_rendering
{
	int		nbr_ray;// same a monoitor width
	int		column_x;// horizotal position of the column to draw  in pixels
	double	dist_wall;// distance between player and wall returned by dda
	double	corrected_dist;// distance between player and wall returned by dda and corrected fish eye
	double	k;// Projection scale factor from world units to screen pixels
	double	ratio;// Apparent wall height on the virtual projection plane at a distance of 1 unit (similar triangles thales)
	double	wall_height; // Projected wall height in pixels
	int		start_y;
	int		end_y;
} t_rendering ;

typedef struct s_data
{
	t_identifier	id;
	t_map			map;
	t_display		display;
	t_player		player;
	t_keys			keys;
	t_mouse			mouse;
	t_time			time;
	t_raycasting	ray;
	t_rendering		render;
	bool			focused;
}	t_data;

#endif
