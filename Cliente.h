// DEFINIÇÃO DE ESTRUTURA E FUNÇÕES PARA CLIENTE

#ifndef CLIENTE_H
#define CLIENTE_H
#include <stddef.h>

typedef struct cliente {
    char nome[100];
    char cpf[15];
    char endereco[200];
    char agencia[8];
    char conta[16];
    char dataNascimento[11];
    char telefone[15];
    char email[100];
    char cep[20];
    char numcasa[10];
    char bairro[50];
    char cidade[50];
    char estado[3];
    char senha[20];
    double saldo;
    int ativo; // 1 para ativo, 0 para inativo
}Cliente;
void cliente_init(Cliente* c);
void cadastrarCliente(Cliente *cliente);
void exibirCliente(const Cliente *cliente);
void atualizarCliente(Cliente *cliente);
void desativarCliente(Cliente *cliente);
void ativarCliente(Cliente *cliente);
void imprimirCliente(const Cliente *cliente);
size_t tamanhoCliente();
#endif
