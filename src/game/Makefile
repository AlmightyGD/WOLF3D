##
## EPITECH PROJECT, 2025
## Wolf3d
## File description:
## 
##

SRCS     =	*.c	\
		mechanics/*.c \
		save_system/*.c	\
		minimap/*.c	\
		other/*.c	\
		raycasting/src/*.c 

NAME    =	libray.a

all     :	$(NAME)

$(NAME):
	gcc -c	$(SRCS) -l csfml-graphics -l csfml-window -l \
	csfml-system -l csfml-audio -lm -lsave -L.
	ar rcs $(NAME) *.o

clean:
	rm -f *.o

fclean:		clean
	rm -f libray.a

re:	fclean all
