//DEFINIÇÃO DE ESTRUTURA E FUNÇÕES PARA LISTA DE CLIENTES
//

#ifndef list_H
#define list_H
#include "Cliente.h"
#include <stddef.h>

typedef struct list_clients {
    Cliente* clients;
    size_t size;
    size_t capacity;
} ListClients;
void list_clients_init(ListClients*);
void list_clients_free(ListClients*);
int list_clients_add(ListClients*, const Cliente*);
int list_clients_remove(ListClients*, const char* conta);
Cliente* list_clients_find_by_conta(const ListClients*, const char* conta);
Cliente* list_clients_find_by_nome(const ListClients*, const char* nome);
size_t list_clients_size(const ListClients*);
#endif