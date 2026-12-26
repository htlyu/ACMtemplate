PYTHON ?= python3
JOBS ?= 3
SAN_JOBS ?= 2
ROUNDS ?= 1000
SAN_ROUNDS ?= 1000
CLANG_FORMAT ?= $(if $(wildcard .build/tools/usr/bin/clang-format),.build/tools/usr/bin/clang-format,clang-format)
XELATEX ?= $(if $(wildcard .build/wrap-tex),.build/wrap-tex,xelatex)
SOURCES := $(shell find algo tests examples bench -type f \( -name '*.hpp' -o -name '*.cpp' -o -name '*.inc' \)) contest.hpp template.cpp
ONLY = $(if $(TEST),--only "$(TEST)")
export CXX

.PHONY: test headers examples sync stress sanitize bench compare trace research research-check verify problems paste single offline demo submit format format-check docs docs-check print-check check clean

test:
	$(PYTHON) -m unittest discover -s tests -p 'test_*.py'
	$(PYTHON) tools/check.py test --jobs $(JOBS) $(ONLY)

headers examples:
	$(PYTHON) tools/check.py $@ --jobs $(JOBS)

stress:
	$(PYTHON) tools/check.py stress --jobs $(JOBS) --rounds $(ROUNDS) $(ONLY)

sanitize:
	$(PYTHON) tools/check.py sanitize --jobs $(SAN_JOBS) --rounds $(SAN_ROUNDS) $(ONLY)

bench:
	$(PYTHON) tools/bench.py

compare:
	$(PYTHON) tools/compare.py --jobs $(JOBS) $(IDS)

trace:
	$(PYTHON) tools/trace_compare.py --jobs $(JOBS) $(IDS)

research:
	$(PYTHON) tools/optimization.py

research-check:
	$(PYTHON) tools/optimization.py --check

problems:
	$(PYTHON) tools/problems.py --jobs $(JOBS) --rounds $(ROUNDS) $(GROUPS)

verify:
	$(PYTHON) tools/verify.py --jobs $(JOBS) $(GROUPS)
	$(PYTHON) tools/verify.py --jobs $(SAN_JOBS) --sanitize $(GROUPS)

paste:
	@$(PYTHON) tools/paste.py $(if $(filter 1,$(FULL)),--full) $(NAME)

single:
	@$(PYTHON) tools/paste.py --standalone $(NAME)

offline:
	$(PYTHON) tools/offline.py

demo:
	@$(PYTHON) tools/paste.py --demo "$(NAME)"

submit:
	@$(PYTHON) tools/paste.py --file "$(FILE)"

sync:
	$(PYTHON) tools/paste.py --sync

format:
	$(CLANG_FORMAT) -i $(SOURCES)
	$(PYTHON) tools/paste.py --sync

format-check:
	@$(PYTHON) tools/paste.py --check
	@$(CLANG_FORMAT) --dry-run --Werror $(SOURCES)

docs:
	$(PYTHON) tools/docs.py --xelatex "$(XELATEX)"
	$(PYTHON) tools/offline.py

docs-check:
	$(PYTHON) tools/docs.py --check
	$(PYTHON) tools/offline.py --check

print-check: docs-check
	$(PYTHON) tools/print_check.py --jobs $(JOBS)

check:
	$(MAKE) format-check docs-check
	$(MAKE) test
	$(MAKE) stress
	$(MAKE) sanitize
	$(MAKE) bench
	$(MAKE) docs

clean:
	@for dir in .build/normal .build/sanitize .build/bench .build/docs \
			.build/compare .build/verify .build/sat_programs; do \
		if test -d "$$dir"; then rm -r "$$dir"; fi; \
	done
