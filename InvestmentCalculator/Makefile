# ==== Project Makefile Configuration ====
# Compiler and Compiler options
CXX = g++
CXXFLAGS = -Wall -I./include
LDFLAGS = 

# gets passed from main make file
ifeq ($(config),Optimize)
	CXXFLAGS += -O3
else ifeq ($(config),Release)
	CXXFLAGS += -O3
	CXXFLAGS += -s
else
	CXXFLAGS += -g
endif


APPNAME = calculator

# Source and Destination Directory for all files
BIN = ../$(config)/$(APPNAME)
OBJDIR = .obj
DEPDIR = .dep
SRCDIR = src


# Finds the locations for Sources, Object, and dependency files
SRC = $(wildcard $(SRCDIR)/*.cpp)
OBJ = $(SRC:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)
DEP = $(OBJ:$(OBJDIR)/%.o=$(DEPDIR)/%.d)

# ALL rule
all: $(BIN)

#==== Utility Functions ===="
# Clean command, clears all executables and object files
clean:
	rm -f $(OBJ) $(DEP) $(BIN)

#==== Compilation Steps ===="

# FINAL Compilation step, produces final binary
$(BIN): $(OBJ)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# Generates Dependency Files
$(DEPDIR)/%.d: $(SRCDIR)/%.cpp
	@mkdir -p $(@D)
	@$(CXX) $(CXXFLAGS) $< -MM -MT $(@:$(DEPDIR)/%.d=$(OBJDIR)/%.o) >$@

# Tell make to use dependency file
-include $(DEP)

# Compiles all translation units, does each one individually
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -o $@ -c $<
