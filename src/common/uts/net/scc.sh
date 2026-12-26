# scc.sh: the name of the segmented compiler of ZEUS 3.21 (4.0: of both systems): scc on the system itself; under the emulator, where
# scc is that of WEGA 3.1, scc321 of host/tools/wbin.sh. The other compilers of the tree cannot take the network: their tables are
# too small, and that of WEGA 3.1 gives a damaged object of tcp_input.c without a message.
IFS=:
for d in $PATH
do
	if [ -f $d/scc321 ]; then echo scc321; exit; fi
done
echo scc
