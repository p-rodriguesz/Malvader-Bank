//CODIGO FONTE DO MODULO BANCO

#include "banco.h"
#include "Cliente.h"
#include "listclients.h"
#include "conta.h"
#include <stdlib.h>
#include <string.h>

void banco_init(Banco* banco) {
    list_clients_init(&banco->clientes);
}
void banco_free(Banco* banco) {
    list_clients_free(&banco->clientes);
}
int banco_loading(Banco *B) {
    return 1;
}
int banco_save(const Banco *B) {
    return 1;
}
int banco_openacc(Banco *B, const Cliente *C) {
    return list_clients_add(&B->clientes, C);
}
int banco_quitacc(Banco *B, const char *conta) {
    return list_clients_remove(&B->clientes, conta);
}
int banco_changedata(Banco *B, const Cliente *C) {      // alterar dados do cliente C com base na conta
    Cliente* client = list_clients_find_by_conta(&B->clientes, C->conta);
    if (!client) return 0;
    strncpy(client->nome, C->nome, sizeof(client->nome));
    strncpy(client->cpf, C->cpf, sizeof(client->cpf));
    strncpy(client->endereco, C->endereco, sizeof(client->endereco));
    strncpy(client->agencia, C->agencia, sizeof(client->agencia));
    strncpy(client->dataNascimento, C->dataNascimento, sizeof(client->dataNascimento));
    strncpy(client->telefone, C->telefone, sizeof(client->telefone));
    strncpy(client->email, C->email, sizeof(client->email));
    strncpy(client->cep, C->cep, sizeof(client->cep));
    strncpy(client->numcasa, C->numcasa, sizeof(client->numcasa));
    strncpy(client->bairro, C->bairro, sizeof(client->bairro));
    strncpy(client->cidade, C->cidade, sizeof(client->cidade));
    strncpy(client->estado, C->estado, sizeof(client->estado));
    strncpy(client->senha, C->senha, sizeof(client->senha));
    return 1;
}
int banco_verifysaldo(const Banco *B, const char *conta, double *saldo) { // verificar saldo da conta
   Cliente* client = list_clients_find_by_conta(&B->clientes, conta);
    if (!client) return 0;
    *saldo = client->saldo;
    return 1;
}
int banco_deposit(Banco *B, const char *conta, double valor) { //deposito de valor na conta
    Cliente* client = list_clients_find_by_conta(&B->clientes, conta);
    if (!client) return 0;
    return depositar(client, valor);
}
int banco_withdraw(Banco *B, const char *conta, double valor) { //Saque de valor na conta
    Cliente *client = list_clients_find_by_conta(&B->clientes, conta);
    if (!client) return 0;
    return sacar(client, valor);
}
Cliente* banco_findclientbconta(const Banco* banco, const char* conta) {
    return list_clients_find_by_conta(&banco->clientes, conta);
}
Cliente* banco_findclientbname(const Banco* banco, const char* nome) {
    return list_clients_find_by_nome(&banco->clientes, nome);
}
size_t banco_clientsize(const Banco* banco) {
    return list_clients_size(&banco->clientes);
}

int banco_buscarinadimplencia(const Banco *B, const char *conta) {
    Cliente* client = list_clients_find_by_conta(&B->clientes, conta);
    if (!client) return -1;
    return client->ativo ? 0 : 1;
}

