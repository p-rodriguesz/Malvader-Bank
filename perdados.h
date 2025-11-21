//DEFINICAO DE PERSISTENCIA DE DADOS

#ifndef PERDADOS_H
#define PERDADOS_H
#include "listclients.h"

void lerlinha(char* buf,size_t tam);
int saveclients(const char* arq,const ListClients* L);
int loadclients(const char* arq,ListClients* L);
int registermov(const char* arq,const char* conta,const char* tipo,double valor,double saldo);
#endif