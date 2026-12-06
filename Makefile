beleg:
	bison -d grammar.y
	flex lexer.l
	gcc -g astnode.c lex.yy.c grammar.tab.c -o koma
	./koma

