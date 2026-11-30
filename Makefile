.PHONY: all roda verifica limpa

all:
	cmake -S . -B build
	cmake --build build

roda: all
	./build/demonstracao

verifica: limpa all
	./build/demonstracao > build/saida.txt
	cat build/saida.txt
	@test "$$(tail -n 1 build/saida.txt)" = "vivos=0"
	@echo "Verificacao concluida com sucesso."

limpa:
	cmake -E remove_directory build

