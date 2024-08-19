# ==== Workspace Global Make file ====
ifeq ($(config),Optimize)
	global_config = Optimize
else ifeq ($(config),Release)
	global_config = Release
else
	global_config = Debug
endif

PROJECTS := InvestmentCalculator 
.PHONY: all clean $(PROJECTS) uninstall install 

all: $(PROJECTS)

InvestmentCalculator: 
	@echo "==== Building ($@) ($(global_config)) ===="
	@$(MAKE) --no-print-directory -C $@ -f Makefile config=$(global_config)

# add Extra rules with the same format, Use name of directory that project is in 

install: all
	@$(MAKE) --no-print-directory -C InvestmentCalculator -f Makefile install config=$(global_config)

uninstall:
	@$(MAKE) --no-print-directory -C InvestmentCalculator -f Makefile uninstall

# add a line for each project, use Directory name
clean:
	@${MAKE} --no-print-directory -C InvestmentCalculator -f Makefile clean config=$(global_config)
