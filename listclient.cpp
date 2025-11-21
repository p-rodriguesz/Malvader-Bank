//CODIGO FONTE DO MODULO LISTCLIENT

#include "listclients.h"
#include <stdlib.h>
#include <string.h>

void list_clients_init(ListClients* list) {
    if (!list) return;
    list->clients = NULL;
    list->size = 0;
    list->capacity = 0;
}

void list_clients_free(ListClients* list) {
    if (!list) return;
    free(list->clients);
    list->clients = NULL;
    list->size = 0;
    list->capacity = 0;
}

int list_clients_add(ListClients* list, const Cliente* client) {
    if (!list || !client) return 0;

    if (list->size >= list->capacity) {
        size_t new_capacity = (list->capacity == 0) ? 10 : list->capacity * 2;
        Cliente* new_clients = (Cliente*)realloc(list->clients, new_capacity * sizeof(Cliente));
        if (!new_clients) return 0;
        list->clients = new_clients;
        list->capacity = new_capacity;
    }
    list->clients[list->size++] = *client;
    return 1;
}

int list_clients_remove(ListClients* list, const char* conta) {
    if (!list || !conta) return 0;

    for (size_t i = 0; i < list->size; i++) {
        if (strcmp(conta, list->clients[i].conta) == 0) {
            list->clients[i] = list->clients[--(list->size)];
            return 1;
        }
    }
    return 0;
}

Cliente* list_clients_find_by_conta(const ListClients* list, const char* conta) {
    if (!list || !conta) return NULL;

    for (size_t i = 0; i < list->size; i++) {
        if (strcmp(conta, list->clients[i].conta) == 0) {
            return &list->clients[i];
        }
    }
    return NULL;
}

Cliente* list_clients_find_by_nome(const ListClients* list, const char* nome) {
    if (!list || !nome) return NULL;

    for (size_t i = 0; i < list->size; i++) {
        if (strcmp(list->clients[i].nome, nome) == 0) {
            return &list->clients[i];
        }
    }
    return NULL;
}

size_t list_clients_size(const ListClients* list) {
    if (!list) return 0;
    return list->size;
}