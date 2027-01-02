# SPDX-License-Identifier: Apache-2.0
ifeq ($(origin CC),default)
ifneq ($(shell command -v clang 2>/dev/null),)
CC := clang
endif
endif

.PHONY: all test test-sanitizers hygiene clean

hygiene:
	@GATE_BASE=""; \
	if [ -n "$$PAEONIA_ORG_GITHUB_DIR" ]; then \
		GATE_BASE="$$PAEONIA_ORG_GITHUB_DIR"; \
	elif [ ! -L "../.github" ] && [ ! -L "../.github/scripts" ] && [ ! -L "../.github/scripts/hygiene_gate.py" ] && [ -f "../.github/scripts/hygiene_gate.py" ]; then \
		GATE_BASE="../.github"; \
	fi; \
	if [ -z "$$GATE_BASE" ] || [ -L "$$GATE_BASE/scripts" ] || [ -L "$$GATE_BASE/scripts/hygiene_gate.py" ] || [ ! -f "$$GATE_BASE/scripts/hygiene_gate.py" ]; then \
		echo "error: safe PaeoniaOS/.github/scripts/hygiene_gate.py not found (symlinks rejected)." >&2; \
		echo "hint: clone https://github.com/PaeoniaOS/.github into ../.github or set PAEONIA_ORG_GITHUB_DIR=<dir>." >&2; \
		exit 1; \
	fi; \
	PYTHONDONTWRITEBYTECODE=1 python3 -O -B "$$GATE_BASE/scripts/hygiene_gate.py" --root . --profile plugin

all:
	$(MAKE) -C plugins/cb1-hdr CC=$(CC) SINK=generic all
	$(MAKE) -C plugins/cb1-hdr CC=$(CC) SINK=xring-o1 all

test:
	$(MAKE) -C plugins/cb1-hdr CC=$(CC) SINK=generic test
	$(MAKE) -C plugins/cb1-hdr CC=$(CC) SINK=xring-o1 test

test-sanitizers:
	$(MAKE) -C plugins/cb1-hdr CC=$(CC) SINK=generic test-sanitizers
	$(MAKE) -C plugins/cb1-hdr CC=$(CC) SINK=xring-o1 test-sanitizers

clean:
	$(MAKE) -C plugins/cb1-hdr clean
