//
//

#ifndef BANCO_H
#define BANCO_H
#include "Cliente.h"
#include "listclients.h"


typedef struct banco {
    ListClients clientes;
} Banco;
void banco_init(Banco* banco);
void banco_free(Banco* banco);
int banco_loading(Banco* B);
int banco_save(const Banco* B);
int banco_openacc(Banco* B, const Cliente* C);
int banco_quitacc(Banco* B, const char* conta);
int banco_changedata(Banco* B, const Cliente* C);
int banco_buscarinadimplencia(const Banco* B,const char* conta);
int banco_verifysaldo(const Banco* B, const char* conta, double* saldo);
int banco_deposit(Banco* B, const char* conta, double valor);
int banco_withdraw(Banco* B, const char* conta, double valor);
Cliente* banco_findclientbconta(const Banco* banco, const char* conta);
Cliente* banco_findclientbname(const Banco* banco, const char* nome);
size_t banco_clientsize(const Banco* banco);
#endif