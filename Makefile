.PHONY: format

format:
	@tools/format.sh $(if $(filter 1,$(CHECK)),--check)
