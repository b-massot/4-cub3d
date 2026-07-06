NAME = cub3D

CC = cc
CFLAGS = -Wall -Wextra -Werror

MLX_DIR = ../minilibx-linux
MLX = $(MLX_DIR)/libmlx.a
LIBFT_DIR = ../libft
LIBFT = $(LIBFT_DIR)/libft.a

INCLUDES = -I$(MLX_DIR) -I../libft -I./includes
LIBS = -L$(MLX_DIR) -lmlx -L$(LIBFT_DIR) -lft -lXext -lX11 -lm -lz

SRCS = main.c \
       rendering/render.c \
       rendering/raycasting.c \
       rendering/textures.c \
       rendering/drawing.c \
       rendering/render_utils.c \
       game/hooks.c \
       game/game.c \
       game/game_init.c \
       parsing/parsing_main.c \
       parsing/identifier_parser.c \
       parsing/texture_extractor.c \
       parsing/color_extractor.c \
       parsing/walls_check.c \
       parsing/validation.c \
       parsing/checker.c \
       parsing/parsing_checks.c \
       parsing/utils.c \
       parsing/error.c \
       parsing/cleanup.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(MLX) $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LIBS)

$(MLX):
	$(MAKE) -C $(MLX_DIR)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c includes/cub3d.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)
	$(MAKE) -C $(MLX_DIR) clean
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)

re: fclean all

bonus: all

.PHONY: all clean fclean re bonus
