CC=gcc
FLAGS=-Wall -Wextra -fsanitize=address
EXEC=packet_maker
FILE=packet_maker.c
OBJ=packet_maker.o

${EXEC}: ${OBJ}
	${CC} ${FLAGS} -o ${EXEC} ${OBJ}

${OBJ}: ${FILE}
	${CC} ${FLAGS} -c ${FILE}

clean:
	rm -f *.o ${EXEC}

all: rebuild

rebuild: clean ${EXEC}
