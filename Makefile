beleg: compile_commands.json out
	bison -d grammar.y
	flex lexer.l
	gcc -g dyn_arr.c code_gen.c semantic_static_analysis.c variable.c condition.c procedure.c statement.c program.c stringlist.c block.c expression.c lex.yy.c grammar.tab.c -o out/koma
	./out/koma


out:
	mkdir -p out


compile_commands.json: Makefile
	bear -- make clean 2>/dev/null || true
	bear -- make


clean:
	rm -f out/koma lex.yy.c grammar.tab.c grammar.tab.h compile_commands.json
