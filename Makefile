# SPDX-License-Identifier: Apache-2.0
ifeq ($(origin CC),default)
ifneq ($(shell command -v clang 2>/dev/null),)
CC := clang
endif
endif

.PHONY: all test test-sanitizers hygiene clean

hygiene:
	@GATE=""; \
	if [ -n "$$PAEONIA_ORG_GITHUB_DIR" ] && [ -f "$$PAEONIA_ORG_GITHUB_DIR/scripts/hygiene_gate.py" ]; then \
		GATE="$$PAEONIA_ORG_GITHUB_DIR/scripts/hygiene_gate.py"; \
	elif [ -f "../.github/scripts/hygiene_gate.py" ]; then \
		GATE="../.github/scripts/hygiene_gate.py"; \
	else \
		echo "error: PaeoniaOS/.github/scripts/hygiene_gate.py not found." >&2; \
		echo "hint: clone https://github.com/PaeoniaOS/.github into ../.github or set PAEONIA_ORG_GITHUB_DIR=<dir>." >&2; \
		exit 1; \
	fi; \
	PYTHONDONTWRITEBYTECODE=1 python3 -O -B "$$GATE" --root . --profile plugin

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
