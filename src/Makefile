FLAGS= -lm -lsubunit -lcheck -lpthread 
CC=gcc -Wall -Wextra -Werror -std=c11
OS=MAC
FUNC_FILES_C=*.c
FUNC_FILES_O=*.o
UNAME_S 		:= $(shell uname -s)
GCOVFLAGS=-fprofile-arcs -ftest-coverage
LIBNAME=s21_string.a
GLFLAGS=--coverage
sourceFilesArray=$(ls sourceFiles)
TEST_FILES = tests/*c
 
ifeq ($(UNAME_S),Linux)
	CHECKFLAGS= -lcheck
	OPEN_CMD = xdg-open
	ADD_LIB = -lcheck -lm -lpthread -lrt -lsubunit
	OS = LINUX
endif
 
ifeq ($(UNAME_S),Darwin)
	CHECKFLAGS= $(shell pkg-config --cflags --libs check)
	OPEN_CMD = open
	ADD_LIB =
endif
 
all: s21_string.a
 
install:
	if [ $(OS) = "LINUX" ]; then \
		sudo apt-get install -y lcov; \
		sudo apt-get install -y check; \
		sudo apt-get install -y libcapture-tiny-perl; \
		sudo apt-get install -y libdatetime-perl; \
	else \
		brew install lcov; \
	fi
 
peer: gcov_report
 
 
build_object_files:
	$(CC) $(FLAGS) $(GCOVFLAGS) $(GLFLAGS) -c $(FUNC_FILES_C)
 
build_library:
	ar rcs $(LIBNAME) $(FUNC_FILES_O)
 
s21_string.a:
	$(CC) $(FLAGS) -c $(FUNC_FILES_C)
	make build_library
	rm -rf *.o
 
test: s21_string.a
	$(CC) $(CHECKFLAGS) $(GLFLAGS) $(GCOVFLAGS) tests/s21_tests.c  -L. s21_string.a  -o s21_test_insert -lcheck $(ADD_LIB)
 
	make start_tests
 
start_tests:
	./s21_test_insert

 
 
gcov_report: clean build_object_files build_library test
	lcov -o tests.info -c -d .  
	genhtml -o report tests.info
	$(OPEN_CMD) report/index.html
	make clean
 
 
clean:
	rm -rf *.o
	rm -rf *.gcno
	rm -rf *.gcov
	rm -rf *.gcda
	rm -rf *.a
	rm -rf *.info
	rm -rf s21_test*
 
rebuild:
	make clean
	make
 
