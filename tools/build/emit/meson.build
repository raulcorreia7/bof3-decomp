# Text files the graph writes into the build directory. text.in holds only the text.
configure_file(input: 'text.in', output: 'compile_commands.json', configuration: cdb)
configure_file(input: 'text.in', output: 'images.sha1', configuration: check_sums)

# Project C flags for one-off compiles and decomp.me.
configure_file(input: 'cflags.in', output: 'cflags.txt', configuration: flag_files)
