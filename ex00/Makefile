SRC     = main.cpp ScalarConverter.cpp
OBJ     = $(SRC:.cpp=.o)
DEP     = $(SRC:.cpp=.d)
CC      = c++
NAME    = program
CFLAGS  = -Wall -Wextra -Werror -std=c++98 -MMD -MP

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

-include $(DEP)

clean:
	rm -f $(OBJ) $(DEP)

fclean: clean
	rm -f $(NAME)

re: fclean all

test: $(NAME) inputs.txt
	@while read -r line; do \
		if [ ! -z "$$line" ]; then \
			echo "=== Test: $$line ==="; \
			./$(NAME) "$$line"; \
			echo; \
		fi; \
	done < inputs.txt

.PHONY: all re clean fclean test
