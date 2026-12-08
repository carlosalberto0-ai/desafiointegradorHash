#include "stdio.h"
#include "stdlib.h"
#define CAP 5

typedef struct no {
	int codigo;
	double tensao;
	struct no* prox;
}no;

typedef struct {
	no* baldes[CAP];
	int quantidade;
}tabelahash;

void inicializar(tabelahash* t);
int hash(int codigo);
no* criarno(int codigo, double tensao);
int cadastro(tabelahash* t, int codigo, double tensao, int n);
int consultar(tabelahash* t, int codigo, int *tensao);
int remover(tabelahash* t, int codigo);
void exibir(const tabelahash* t);
void liberar(tabelahash* t);

int main() {
	tabelahash t;
	inicializar(&t);

	return 0;
}

void inicializar(tabelahash* t) {
	for (int i = 0; i < CAP; i++) {
		t->baldes[i] = NULL;
	}
	t->quantidade = 0;
}

int hash(int codigo) {
	if (codigo < 0) return 0;

	return codigo % CAP;
}

no* criarno(int codigo, double tensao) {
	no* novo = malloc(sizeof * novo);
	if (novo == NULL) return NULL;

	novo->codigo = codigo;
	novo->tensao = tensao;
	novo->prox = NULL;

	return novo;
}

int cadastro(tabelahash* t, int codigo, double tensao, int n) {
	if (t == NULL || codigo < 0) return 0;
	int i = hash(codigo);
	if (n == 0) { // usuario escolheu atualizar
		no* atual = t->baldes[i];

		while (atual != NULL) {
			if (atual->codigo == codigo) {
				atual->tensao = tensao;
				return 1;
			}
			atual = atual->prox;
		}
		return 0;
	}
	// só sai caso nao exista a chave existente já
	if (n == 1) { // usuario escolheu cadastrar
		no* novo = criarno(codigo, tensao);
		if (novo == NULL) return 0;

		novo->prox = t->baldes[i];
		t->baldes[i] = novo;
		t->quantidade++;
		return 1;
	}
}

int consultar(tabelahash* t, int codigo, int *tensao) {
	if (t == NULL || codigo < 0) return 0;
	int i = hash(codigo);

	no* atual = t->baldes[i];

	while (atual != NULL) {
		if (atual->codigo == codigo) {
			*tensao = atual->tensao;
			return 1;
		}
		atual = atual->prox;
	}

	return 0;
}

int remover(tabelahash* t, int codigo) {
	if (t == NULL || codigo < 0) return 0;
	int i = hash(codigo);

	no* atual = t->baldes[i];
	no* ant = NULL;

	while (atual != NULL) {
		if (atual->codigo == codigo) {
			if (ant == NULL) {
				t->baldes[i] = atual->prox;
				t->quantidade--;
				free(atual);
				return 1;
			}
			else {
				ant->prox = atual->prox;
				t->quantidade--;
				free(atual);
				return 1;
			}
		}
		ant = atual;
		atual = atual->prox;
	}
	return 0;
}

void exibir(const tabelahash* t) {
	for (int i = 0; i < CAP; i++) {
		if (t->baldes[i] == NULL) printf("Balde %d esta vazio", i);
		else {
			no* atual = t->baldes[i];

			while (atual != NULL) {
				printf("\tBalde %d, codigo: %d, tensao %.2lf\t \n", i, atual->codigo, atual->tensao);
				atual = atual->prox;
			}
			printf("NULL");
		}
	}
}

void liberar(tabelahash* t){
	for (int i = 0; i < CAP; i++) {
		no* atual = t->baldes[i];
		while (atual != NULL) {
			no* prox = atual->prox;
			free(atual);
			atual = prox;
		}
		t->baldes[i] = NULL;
	}
	t->quantidade = 0;
}