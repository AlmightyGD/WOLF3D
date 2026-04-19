##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## For using the dda algorithm
##

SRCS	=	src/cast_the_rays.c	\
		src/compute_distances.c	\
		src/horizontal_dist.c	\
		src/vertical_dist.c	\

NAME	=	libraycast.a

all	:
	gcc -g3 -c $(SRCS)
	ar rc $(NAME) *.o

clean:
	rm -f *o
	rm -f src/*~ & rm -f include/*~ & rm -f *~ &
	rm -f src/*# & rm -f include/*# & rm -f *#

fclean:
	rm -f $(NAME)

re:	fclean all
