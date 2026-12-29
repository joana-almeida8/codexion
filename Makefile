NAME = codexion
PARSE = srcs/parse/
SIM = srcs/simulation/
OBJ_DIR = objs

SRCS = srcs/main.c \
		srcs/errors.c \
		$(PARSE)parse.c \
		$(PARSE)parse_utils.c \
		$(SIM)manager.c \
		$(SIM)init.c \
		$(SIM)free.c \
		$(SIM)threads.c \

OBJS = $(addprefix $(OBJ_DIR)/, $(notdir $(SRCS:.c=.o)))

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -g -fsanitize=address
RM = rm -rf

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

$(OBJ_DIR)/%.o: srcs/%.c
	@mkdir -p $(OBJ_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: srcs/parse/%.c
	@mkdir -p $(OBJ_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: srcs/simulation/%.c
	@mkdir -p $(OBJ_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@$(RM) $(OBJ_DIR)
	@echo "All objects removed."

fclean: clean
	@$(RM) $(NAME)
	@echo "Program '$(NAME)' removed."

re: fclean all
