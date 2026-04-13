all: clean compile run

compile:main.cpp Class.hpp Class.cpp
	@echo "-------------------------------------------"
	@echo "Compiling..."
	@g++ -std=c++17 main.cpp Class.cpp -o myOs
run:
	@echo "-------------------------------------------"
	@echo "Running the program...."
	@echo "======================================================================="
	@./myOs
	@echo "======================================================================="
	@echo "Completed execution."

clean:
	@echo "-------------------------------------------"
	@echo "Cleaning..."
	@rm -f myOs
