CC = gcc
# Use -ll for macOS, -lfl for Linux
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    LIBS = -ll
else
    LIBS = -lfl
endif
LEX = flex
YACC = bison

all : minic

minic: lex.yy.c minic.tab.c parser.c icg.c table.c lexlog.c
	$(CC) -o $@ $^ $(LIBS) -w

minic.tab.c: minic.y
	$(YACC) -d $^

lex.yy.c: scanner.l
	$(LEX) -t $^ > $@

clean:
	-rm -f *.o minic lex.yy.c *.tab.* *.ast *.uco *.lex 
