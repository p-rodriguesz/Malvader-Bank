//DEFINICAO DE ESTRUTURA
#ifndef CONTA_H
#define CONTA_H
#include "listclients.h"
#include <stddef.h>

int open_conta(ListClients* L, const Cliente* novo);
int quit_conta(ListClients* L, const char* conta);
int depositar(Cliente* c, double valor);
int sacar(Cliente* c, double valor);

#endif
