//
// CODIGO FONTE DO MODULO CLIENTE

#include "Cliente.h"
#include <string.h>
#include <stdio.h>

void cliente_init(Cliente* c) {
    memset(c, 0, sizeof(Cliente));
    strcpy(c->estado, "DF");
    c->saldo = 0.0;
    c->ativo = 1;
}

void cliente_padrao(Cliente* c) {
    cliente_init(c);
}

int cliente_cmp_nome(const Cliente* a, const Cliente* b) {
    return strcmp(a->nome, b->nome);
}

int cliente_cmp_conta(const Cliente* a, const Cliente* b) {
    return strcmp(a->conta, b->conta);
}

void imprimirCliente(const Cliente* c) {
    if (!c) return;
    printf("Agencia: %s\nConta: %s\nNome: %s\nCPF: %s\nSaldo: %.2f\nStatus: %s\n",
           c->agencia, c->conta, c->nome, c->cpf, c->saldo,
           c->ativo ? "Ativo" : "Inativo");
}

void imprimir_dados_cliente(const Cliente* c) {
    imprimirCliente(c);
}

void cadastrarCliente(Cliente *cliente) {
    // Placeholder para integração futura
    (void)cliente;
}

void exibirCliente(const Cliente *cliente) {
    imprimirCliente(cliente);
}

void atualizarCliente(Cliente *cliente) {
    // Placeholder para integração futura
    (void)cliente;
}

void desativarCliente(Cliente *cliente) {
    if (cliente) cliente->ativo = 0;
}

void ativarCliente(Cliente *cliente) {
    if (cliente) cliente->ativo = 1;
}

size_t tamanhoCliente() {
    return sizeof(Cliente);
}