NAME_MANDATORY = so_long
NAME_BONUS = so_long_bonus

CC = gcc
CFLAGS = -Wall -Werror -Wextra -I includes -I./libft -I minilibx

ifeq ($(shell uname -s), Linux)
	MLX_FLAGS = -Lminilibx -lmlx -lXext -lX11
else
	MLX_FLAGS = -Lminilibx -lmlx -framework OpenGL -framework -AppKit
endif

LIBFT_DIR = libft
LIBFT_LIB = $(LIBFT_DIR)/libft.a

MLX_DIR= minilibx

# Mandatory Part
SRC_MANDATORY_DIR = src
SRC_MANDATORY = $(SRC_MANDATORY_DIR)/flood_fill.c \
				$(SRC_MANDATORY_DIR)/init_textures.c \
				$(SRC_MANDATORY_DIR)/key_handler.c \
				$(SRC_MANDATORY_DIR)/map_parser.c \
				$(SRC_MANDATORY_DIR)/map_validator.c \
				$(SRC_MANDATORY_DIR)/player_moves.c \
				$(SRC_MANDATORY_DIR)/render_map.c \
				$(SRC_MANDATORY_DIR)/so_long.c \
				$(SRC_MANDATORY_DIR)/utils.c
OBJ_MANDATORY_DIR = obj/mandatory
OBJ_MANDATORY = $(patsubst $(SRC_MANDATORY_DIR)/%.c, $(OBJ_MANDATORY_DIR)/%.o, $(SRC_MANDATORY))

# Bonus Part
SRC_BONUS_DIR = src_bonus
SRC_BONUS = $(SRC_BONUS_DIR)/enemy_bonus.c \
			$(SRC_BONUS_DIR)/exit_bonus.c \
			$(SRC_BONUS_DIR)/flood_fill_bonus.c \
			$(SRC_BONUS_DIR)/game_loop_bonus.c \
			$(SRC_BONUS_DIR)/map_parser_bonus.c \
			$(SRC_BONUS_DIR)/map_validator_bonus.c \
			$(SRC_BONUS_DIR)/player_moves_bonus.c \
			$(SRC_BONUS_DIR)/process_move_bonus.c \
			$(SRC_BONUS_DIR)/render_bonus.c \
			$(SRC_BONUS_DIR)/so_long_bonus.c \
			$(SRC_BONUS_DIR)/texture_loader_bonus.c \
			$(SRC_BONUS_DIR)/utils_bonus.c
OBJ_BONUS_DIR = obj/bonus
OBJ_BONUS = $(patsubst $(SRC_BONUS_DIR)/%.c, $(OBJ_BONUS_DIR)/%.o, $(SRC_BONUS))

# Default rule
all: $(MLX_DIR) $(LIBFT_DIR) $(NAME_MANDATORY)

# Mandatory compilation
$(NAME_MANDATORY): $(OBJ_MANDATORY) $(LIBFT_LIB)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(OBJ_MANDATORY) $(LIBFT_LIB) $(MLX_FLAGS) -o $(NAME_MANDATORY)

$(OBJ_MANDATORY_DIR)/%.o: $(SRC_MANDATORY_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@


# Bonus compilation
bonus: $(MLX_DIR) $(LIBFT_LIB) $(NAME_BONUS)

$(NAME_BONUS): $(OBJ_BONUS) $(LIBFT_LIB)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(OBJ_BONUS) $(LIBFT_LIB) $(MLX_FLAGS) -o $(NAME_BONUS)

$(OBJ_BONUS_DIR)/%.o: $(SRC_BONUS_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Libft compilation
$(LIBFT_LIB):
	@make -C $(LIBFT_DIR)

# MiniLibX compilation
$(MLX_DIR):
	@make -C $(MLX_DIR)

# Cleanup rules
clean:
	rm -rf obj
	@make -C $(LIBFT_DIR) clean
	@make -C $(MLX_DIR) clean

fclean: clean
	rm -rf $(NAME_MANDATORY) $(NAME_BONUS)
	@make -C $(LIBFT_DIR) fclean
	@make -C $(MLX_DIR) clean

re: fclean all

.PHONY: all clean fclean bonus re minilibx
