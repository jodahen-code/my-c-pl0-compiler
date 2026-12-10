run_beleg: compile_beleg
	./bin/s87568_cpl032

compile_beleg: bin
	bison -d grammar.y
	flex --header-file=lexer.h lexer.l
	gcc -g dyn_arr.c code_gen.c semantic_static_analysis.c variable.c condition.c procedure.c statement.c program.c stringlist.c block.c expression.c lex.yy.c grammar.tab.c parser.c -o bin/s87568_cpl032

compile_commands.json: Makefile
	bear -- make compile_beleg

bin:
	mkdir -p bin

clean:
	rm -f lex.yy.c grammar.tab.c grammar.tab.h compile_commands.json lexer.h

# Test targets for each PL/0 test file
test: test_hello_world test_variables test_arithmetic test_if_statement test_while_loop test_procedure test_nested_procedures test_factorial test_comparisons test_nested_blocks test_negative_numbers test_division test_complex_expression test_odd_check test_read_input test_empty_program test_sum_1_to_n test_power test_gcd test_multiple_vars test_simple vorlesungs_tests

bin/s87568_cpl032: compile_beleg

test_hello_world: bin/s87568_cpl032
	./bin/s87568_cpl032  pl0_testfiles/hello_world.pl0
	@echo "=== hello_world ==="
	@r2432 pl0_testfiles/hello_world.cl0 || true
	@outCl0 pl0_testfiles/hello_world.cl0 > pl0_testfiles/hello_world.out.txt || true

test_variables: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/variables.pl0
	@echo "=== variables ==="
	@r2432 pl0_testfiles/variables.cl0 || true
	@outCl0 pl0_testfiles/variables.cl0 > pl0_testfiles/variables.out.txt || true

test_arithmetic: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/arithmetic.pl0
	@echo "=== arithmetic ==="
	@r2432 pl0_testfiles/arithmetic.cl0 || true
	@outCl0 pl0_testfiles/arithmetic.cl0 > pl0_testfiles/arithmetic.out.txt || true

test_if_statement: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/if_statement.pl0
	@echo "=== if_statement ==="
	@r2432 pl0_testfiles/if_statement.cl0 || true
	@outCl0 pl0_testfiles/if_statement.cl0 > pl0_testfiles/if_statement.out.txt || true

test_while_loop: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/while_loop.pl0
	@echo "=== while_loop ==="
	@r2432 pl0_testfiles/while_loop.cl0 || true
	@outCl0 pl0_testfiles/while_loop.cl0 > pl0_testfiles/while_loop.out.txt || true

test_repeat_until_loop: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/repeat_until.pl0
	@echo "=== repeat until ==="
	@r2432 pl0_testfiles/repeat_until.cl0 || true
	@outCl0 pl0_testfiles/repeat_until.cl0 > pl0_testfiles/repeat_until.out.txt || true

test_procedure: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/procedure.pl0
	@echo "=== procedure ==="
	@r2432 pl0_testfiles/procedure.cl0 || true
	@outCl0 pl0_testfiles/procedure.cl0 > pl0_testfiles/procedure.out.txt || true

test_nested_procedures: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/nested_procedures.pl0
	@echo "=== nested_procedures ==="
	@r2432 pl0_testfiles/nested_procedures.cl0 || true
	@outCl0 pl0_testfiles/nested_procedures.cl0 > pl0_testfiles/nested_procedures.out.txt || true

test_factorial: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/factorial.pl0
	@echo "=== factorial ==="
	@r2432 pl0_testfiles/factorial.cl0 || true
	@outCl0 pl0_testfiles/factorial.cl0 > pl0_testfiles/factorial.out.txt || true

test_comparisons: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/comparisons.pl0
	@echo "=== comparisons ==="
	@r2432 pl0_testfiles/comparisons.cl0 || true
	@outCl0 pl0_testfiles/comparisons.cl0 > pl0_testfiles/comparisons.out.txt || true

test_nested_statementlists: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/nested_statementlists.pl0
	@echo "=== nested_statementlists ==="
	@r2432 pl0_testfiles/nested_statementlists.cl0 || true
	@outCl0 pl0_testfiles/nested_statementlists.cl0 > pl0_testfiles/nested_statementlists.out.txt || true

test_negative_numbers: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/negative_numbers.pl0
	@echo "=== negative_numbers ==="
	@r2432 pl0_testfiles/negative_numbers.cl0 || true
	@outCl0 pl0_testfiles/negative_numbers.cl0 > pl0_testfiles/negative_numbers.out.txt || true

test_division: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/division.pl0
	@echo "=== division ==="
	@r2432 pl0_testfiles/division.cl0 || true
	@outCl0 pl0_testfiles/division.cl0 > pl0_testfiles/division.out.txt || true

test_complex_expression: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/complex_expression.pl0
	@echo "=== complex_expression ==="
	@r2432 pl0_testfiles/complex_expression.cl0 || true
	@outCl0 pl0_testfiles/complex_expression.cl0 > pl0_testfiles/complex_expression.out.txt || true

test_odd_check: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/odd_check.pl0
	@echo "=== odd_check ==="
	@r2432 pl0_testfiles/odd_check.cl0 || true
	@outCl0 pl0_testfiles/odd_check.cl0 > pl0_testfiles/odd_check.out.txt || true

test_read_input: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/read_input.pl0
	@echo "=== read_input ==="
	@r2432 pl0_testfiles/read_input.cl0 || true
	@outCl0 pl0_testfiles/read_input.cl0 > pl0_testfiles/read_input.out.txt || true

test_empty_program: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/empty_program.pl0
	@echo "=== empty_program ==="
	@r2432 pl0_testfiles/empty_program.cl0 || true
	@outCl0 pl0_testfiles/empty_program.cl0 > pl0_testfiles/empty_program.out.txt || true

test_sum_1_to_n: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/sum_1_to_n.pl0
	@echo "=== sum_1_to_n, n = 100 ==="
	@r2432 pl0_testfiles/sum_1_to_n.cl0 || true
	@outCl0 pl0_testfiles/sum_1_to_n.cl0 > pl0_testfiles/sum_1_to_n.out.txt || true

test_power: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/power.pl0
	@echo "=== power ==="
	@r2432 pl0_testfiles/power.cl0 || true
	@outCl0 pl0_testfiles/power.cl0 > pl0_testfiles/power.out.txt || true

test_gcd: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/gcd.pl0
	@echo "=== gcd 48 and 18  ==="
	@r2432 pl0_testfiles/gcd.cl0 || true
	@outCl0 pl0_testfiles/gcd.cl0 > pl0_testfiles/gcd.out.txt || true

test_multiple_vars: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/multiple_vars.pl0
	@echo "=== multiple_vars ==="
	@r2432 pl0_testfiles/multiple_vars.cl0 || true
	@outCl0 pl0_testfiles/multiple_vars.cl0 > pl0_testfiles/multiple_vars.out.txt || true

test_simple: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/simple.pl0
	@echo "=== simple ==="
	@r2432 pl0_testfiles/simple.cl0 || true
	@outCl0 pl0_testfiles/simple.cl0 > pl0_testfiles/simple.out.txt || true








# vorlesungs_tests:
test_fak_lecture: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/lecture_pl0_scripts/fak.pl0
	@echo "=== fak ==="
	@outCl0 pl0_testfiles/lecture_pl0_scripts/fak.cl0 > pl0_testfiles/lecture_pl0_scripts/fak.out.txt || true
	@r2432 pl0_testfiles/lecture_pl0_scripts/fak.cl0 || true


test_fak_2_lecture: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/lecture_pl0_scripts/fak_2.pl0
	@echo "=== fak_2 ==="
	@outCl0 pl0_testfiles/lecture_pl0_scripts/fak_2.cl0 > pl0_testfiles/lecture_pl0_scripts/fak_2.out.txt || true
	@r2432 pl0_testfiles/lecture_pl0_scripts/fak_2.cl0 || true

test_min_to_max: bin/s87568_cpl032
	./bin/s87568_cpl032 pl0_testfiles/lecture_pl0_scripts/min_to_max.pl0
	@echo "=== min_to_max ==="
	@outCl0 pl0_testfiles/lecture_pl0_scripts/min_to_max.cl0 > pl0_testfiles/lecture_pl0_scripts/min_to_max.out.txt || true
	@r2432 pl0_testfiles/lecture_pl0_scripts/min_to_max.cl0 || true

