# This is a makefile for compiling your whole project.
# It is used to compile all the source files in the src directory and link them together.
# It is also used to clean up the build directory and remove all the object files and the executable.
# The makefile is used to compile the project using the gcc compiler.

# Things to explore:
# - Linux, MacOS, WSL for Windows
# - Makefile variables
# - Makefile rules
# - Makefile targets
# - Makefile dependencies
# - Makefile commands

# ---------------------- Example makefile for a C project ----------------------

# This is variable that specifies the compiler to use.
CC = gcc
# This is variable that specifies the compiler flags to use.
CFLAGS = -Wall -Wextra -std=c99

# This is variable that specifies the source files to compile.
SRCS = main.c \
       F01_login.c \
       F02_registerPasien.c \
       F03_logout.c \
       F04_lupaPassword.c \
       F05_help.c \
       F06_S01_denahRumahSakit.c \
       F10_tambahDokter.c \
       F18_exit.c \
       utils.c

# This is variable that specifies the object files to create.
OBJS = $(SRCS:.c=.o)

# This is variable that specifies the name of the executable file.
TARGET = rs-nimons

# This is variable that specifies target compile directory.
TARGET_DIR = build


# TODO: Explore best practices for makefiles
# HINT: Do step by step compilation and linking (e.g. compile all .c files to .o files, then link them together to create the executable)
# HINT: Specify output directory for object files and executable (e.g. build/) and ignore the build directory in the git repository


# This is default target that is used to compile the project.
main: $(TARGET_DIR)/$(TARGET)
	@echo "Build complete."

# This rule compiles each .c file to .o and places it in build/
$(TARGET_DIR)/%.o: %.c
	@mkdir -p $(TARGET_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Rule to build the executable from object files
$(TARGET_DIR)/$(TARGET): $(SRCS)
	@mkdir -p $(TARGET_DIR)
	$(CC) $(CFLAGS) $^ -o $@

# This target is used to compile all the source files in the src directory and link them together.
clean:
	rm -rf build
	rm -f *.o *.out *.exe *.a *.so *.dll *.dSYM *.pdb *.ilk *.idb *.lib *.exp
