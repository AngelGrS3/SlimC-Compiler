
CC = gcc
BISON = bison
FLEX = flex

BUILD = build
SRC = src

all: $(BUILD)/mini_compilador

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/parser.tab.c $(BUILD)/parser.tab.h &: $(SRC)/parser.y | $(BUILD)
	$(BISON) -d -o $(BUILD)/parser.tab.c $(SRC)/parser.y

$(BUILD)/lex.yy.c: $(SRC)/lexer.l $(BUILD)/parser.tab.h
	$(FLEX) -o $(BUILD)/lex.yy.c $(SRC)/lexer.l

$(BUILD)/mini_compilador: $(BUILD)/parser.tab.c $(BUILD)/lex.yy.c
	$(CC) $(BUILD)/parser.tab.c $(BUILD)/lex.yy.c -o $@ -lfl

clean:
	rm -f $(BUILD)/*

.PHONY: all clean
