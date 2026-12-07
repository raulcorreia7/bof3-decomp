# bof3-decomp front door: thin wrappers over Meson (the build graph) and tools/*. No logic lives here.
# Run `make help`. Without make: tools/README.md lists every `meson compile -C build/meson <name>`.

SHELL := bash
.SHELLFLAGS := -eu -o pipefail -c
.DELETE_ON_ERROR:
MAKEFLAGS += --no-builtin-rules
.DEFAULT_GOAL := help

# The pinned Meson, Ninja and formatters in .venv win over the host's, so every step sees one version.
export PATH := $(CURDIR)/.venv/bin:$(PATH)

BLD ?= build/meson
JOBS ?= $(shell nproc 2>/dev/null || echo 4)
SETUP_ARGS ?= --dev
FUNC ?=
MESON := meson
COMPILE = $(MESON) compile -C $(BLD) -j $(JOBS)

.PHONY: help setup doctor build check gate pre-push test format clean distclean \
  archives disc verify-disc report match need-meson need-payloads need-disc need-cli

help: ## List the targets (default).
	@echo "bof3-decomp: Meson builds the images; make only names the steps."
	@awk -F':.*## ' '/^[a-z%-]+:.*## /{gsub(/%/,"<image>",$$1); printf "  %-14s %s\n", $$1, $$2}' $(MAKEFILE_LIST)
	@echo "Variables: JOBS=$(JOBS) (parallel jobs), SETUP_ARGS='$(SETUP_ARGS)' (tools/setup.sh options), CHECK=1 (format: verify only),"
	@echo "  FUNC='<target>@0x<ADDR>' or '<target> <Name>' (match), BLD=$(BLD) (Meson build folder), BOF3_CLI=<path> (the bof3 command)."

need-meson:
	@command -v $(MESON) >/dev/null 2>&1 || { echo "make: Meson is missing. Run: make setup" >&2; exit 1; }
need-payloads: need-meson
	@[ -x .venv/bin/python ] && [ -x toolchains/gcc-2.7.2-psx/gcc ] || { echo "make: the Python environment or the compiler is missing. Run: make setup" >&2; exit 1; }
	@[ -d build/bin ] || [ -d build/disc ] || { echo "make: no extracted disc (build/disc). Put your disc in inputs/external, then run: make setup" >&2; exit 1; }
need-disc: need-payloads
	@[ -d build/disc ] || { echo "make: build/disc is missing. Put your disc in inputs/external, then run: make setup" >&2; exit 1; }
need-cli:
	@for c in "$${BOF3_CLI:-}" build/rust/release/bof3 tools/bof3-tools/bin/bof3; do [ -n "$$c" ] && command -v "$$c" >/dev/null 2>&1 && exit 0; done; \
	  echo "make: no bof3 command. Run: make -C tools/bof3-tools build, or set BOF3_CLI=<path>" >&2; exit 1

# Meson is configured by setup; configure it once when only the folder is missing.
$(BLD)/build.ninja: | need-meson
	$(MESON) setup $(BLD) .

setup: ## Install the toolchain, extract the disc, configure Meson (SETUP_ARGS).
	tools/setup.sh $(SETUP_ARGS)

doctor: ## List the host tools setup needs and which are missing.
	tools/setup.sh --dev --check

build: need-payloads $(BLD)/build.ninja ## Build every image.
	$(COMPILE)

check: need-payloads $(BLD)/build.ninja ## Build every image and compare each with its retail SHA-1.
	$(COMPILE) check

check-%: need-payloads $(BLD)/build.ninja ## Check one image or one Meson check, for example check-exe+slus_004_22.
	$(COMPILE) check-$*

archives: need-disc need-cli $(BLD)/build.ninja ## Repack every EMI archive with the built images in place.
	$(COMPILE) archives

disc: need-disc need-cli $(BLD)/build.ninja ## Rebuild the disc in build/disc-rebuild and compare every file and both tracks.
	$(COMPILE) disc

verify-disc: need-disc ## Check your disc dump and its extracted files against the manifest.
	.venv/bin/python tools/disc.py verify --no-images

report: need-payloads $(BLD)/build.ninja ## Write build/report.json, the status site input (needs objdiff-cli).
	$(COMPILE) report

match: need-payloads $(BLD)/build.ninja ## Compare one function with retail: make match FUNC=exe/slus_004_22@0x8015C9CC.
	@[ -n "$(FUNC)" ] || { echo "make: set FUNC='<target>@0x<ADDR>' or FUNC='<target> <Name>'" >&2; exit 1; }
	tools/match.sh $(FUNC)

test: need-meson $(BLD)/build.ninja ## Run the tool tests (pytest, from setup --dev).
	$(MESON) test -C $(BLD) --print-errorlogs

format: ## Format C, Python, TOML and Markdown; CHECK=1 only verifies.
	tools/format.sh $(if $(filter 1,$(CHECK)),--check)

gate: need-meson $(BLD)/build.ninja ## The full gate: every check a push needs (commit first).
	$(COMPILE) pre-push

pre-push: gate ## Same as gate.

clean: ## Remove built objects, images, the report and scratch; keep the disc, venv and Meson setup.
	if [ -f $(BLD)/build.ninja ]; then $(MESON) compile -C $(BLD) --clean >/dev/null; fi
	rm -rf work build/report.json build/pre-push

distclean: clean ## Also remove the Meson folder and .venv; keep the disc and toolchains.
	rm -rf $(BLD) .venv
