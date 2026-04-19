##
## EPITECH PROJECT, 2025
## WOLF3d
## File description:
## Makefile for the save system
##


SRCS     =	*.c	\

NAME    =	libsave.a

all     :	$(NAME)

$(NAME):
	gcc -c	$(SRCS)
	ar rcs $(NAME) *.o

clean:
	rm -f *.o

fclean:		clean
	rm -f libsave.a

re:	fclean all
