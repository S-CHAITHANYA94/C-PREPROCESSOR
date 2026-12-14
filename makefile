
OBJS = main.o headerfileinclusion.o commentremoval.o macroreplacement.o

target = my_preprocessor

CC = gcc

exe : ${OBJS}
	$(CC) $(OBJS) -o my_preprocessor

main.o : main.c
	$(CC) -c $^

headerfileinclusion.o : headerfileinclusion.c
	$(CC) -c $^

commentremoval.o : commentremoval.c
	$(CC) -c $^

macroreplacement.o : macroreplacement.c
	$(CC) -c $^

clear:
	@echo "clearing please wait..."
	@rm -fv *.o my_preprocessor temp1.c temp2.c
