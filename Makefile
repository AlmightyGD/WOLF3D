##
## EPITECH PROJECT, 2025
## a Makefile
## File description:
## A Makefile
##

ERROR   = Wall-Wextra-Werror


SRC     =	./src/*.c\


NEWSRC	= 	./src/my_strlen.c	\
		./src/my_strcmp.c	\
		./src/check_integers.c	\
		./src/check_alpha.c	\
		./src/count_params.c	\
		./src/count_char.c

NAME    = wolf3d

TEST 	= tests/*.c

OPT	= --coverage -lcriterion

all: $(NAME)

$(NAME) :
		make -C src/game
	      mv src/game/libray.a .
	gcc -o $(NAME) $(SRC) -lray -L. -l csfml-graphics -l csfml-window -l csfml-system -l csfml-audio -lm -g3

clean   :
	rm -f *.o
	rm -f *~
	rm -f ./src/*~
	rm -f ./src/*#
	rm -f *#
	rm -f coding-style-reports.log
	rm -f *.gcno *.gcda unit_tests

fclean  :
	rm -f $(NAME)

re      :	fclean all

unit_tests:	fclean all clean
	gcc -o unit_tests $(TEST) $(NEWSRC) $(OPT)

tests_run:	unit_tests
	./unit_tests --verbose

BRANCHES:
	gcovr --exclude tests

.phony: all tests_run fclean
