// SISTEMA BANCARIO BIBLIOTECA C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "banco.h"
#include "Cliente.h"

#define ARQ_CLIENTES "dataeclientes.txt"
#define ARQ_MOV "dataemovimentos.txt"

// ============================================================================
// FUNÇÕES AUXILIARES DE INPUT
// ============================================================================

static void limpar_entrada(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

static void ler_string(const char* prompt, char* buffer, size_t tamanho) {
    printf("%s", prompt);
    if (fgets(buffer, (int)tamanho, stdin)) {
        buffer[strcspn(buffer, "\n")] = '\0';
    } else {
        buffer[0] = '\0';
    }
}

// ============================================================================
// MENU PRINCIPAL
// ============================================================================

static void exibir_menu(void) {
    printf("\n");
    printf("====================================\n");
    printf("     BANCO MALVADER - MENU PRINCIPAL\n");
    printf("====================================\n");
    printf("1 - Abrir conta\n");
    printf("2 - Encerrar conta\n");
    printf("3 - Consultar dados\n");
    printf("4 - Alterar dados\n");
    printf("5 - Depositar\n");
    printf("6 - Sacar\n");
    printf("7 - Listar por nome\n");
    printf("8 - Listar por conta\n");
    printf("9 - Consultar saldo\n");
    printf("0 - Sair\n");
    printf("====================================\n");
}

static int obter_opcao(void) {
    exibir_menu();
    char buffer[64];
    printf("Escolha uma opcao: ");
    if (!fgets(buffer, sizeof(buffer), stdin)) return 0;

    int opcao = atoi(buffer);
    return opcao;
}

// ============================================================================
// LEITURA DE DADOS DO CLIENTE
// ============================================================================

static void ler_cliente(Cliente* c) {
    if (!c) return;

    cliente_init(c);
    ler_string("Agencia: ", c->agencia, sizeof(c->agencia));
    ler_string("Conta: ", c->conta, sizeof(c->conta));
    ler_string("Nome: ", c->nome, sizeof(c->nome));
    ler_string("CPF: ", c->cpf, sizeof(c->cpf));
    ler_string("Data nasc (AAAA-MM-DD): ", c->dataNascimento, sizeof(c->dataNascimento));
    ler_string("Endereco: ", c->endereco, sizeof(c->endereco));
    ler_string("Telefone: ", c->telefone, sizeof(c->telefone));
    ler_string("Email: ", c->email, sizeof(c->email));
    ler_string("CEP: ", c->cep, sizeof(c->cep));
    ler_string("Numero da casa: ", c->numcasa, sizeof(c->numcasa));
    ler_string("Bairro: ", c->bairro, sizeof(c->bairro));
    ler_string("Cidade: ", c->cidade, sizeof(c->cidade));
    ler_string("Estado (UF): ", c->estado, sizeof(c->estado));
    ler_string("Senha: ", c->senha, sizeof(c->senha));
}

// ============================================================================
// OPERAÇÕES DO BANCO
// ============================================================================

static void operacao_abrir_conta(Banco* b) {
    if (!b) return;
    Cliente c;
    ler_cliente(&c);
    if (banco_openacc(b, &c)) {
        printf("\n[SUCESSO] Conta aberta com sucesso!\n");
    } else {
        printf("\n[ERRO] Falha ao abrir conta!\n");
    }
}

static void operacao_encerrar_conta(Banco* b) {
    if (!b) return;
    char conta[16];
    ler_string("Digite o numero da conta a encerrar: ", conta, sizeof(conta));
    if (banco_quitacc(b, conta)) {
        printf("\n[SUCESSO] Conta encerrada com sucesso!\n");
    } else {
        printf("\n[ERRO] Falha ao encerrar conta!\n");
    }
}

static void operacao_consultar_dados(Banco* b) {
    if (!b) return;
    char conta[16];
    ler_string("Digite o numero da conta a consultar: ", conta, sizeof(conta));
    Cliente* cliente = banco_findclientbconta(b, conta);
    if (cliente) {
        printf("\n");
        imprimirCliente(cliente);
    } else {
        printf("\n[AVISO] Conta nao encontrada!\n");
    }
}

static void operacao_alterar_dados(Banco* b) {
    if (!b) return;
    Cliente c;
    ler_cliente(&c);
    if (banco_changedata(b, &c)) {
        printf("\n[SUCESSO] Dados alterados com sucesso!\n");
    } else {
        printf("\n[ERRO] Falha ao alterar dados!\n");
    }
}

static void operacao_depositar(Banco* b) {
    if (!b) return;
    char conta[16];
    char valor_str[64];

    ler_string("Digite o numero da conta: ", conta, sizeof(conta));
    ler_string("Digite o valor a depositar: ", valor_str, sizeof(valor_str));

    double valor = atof(valor_str);
    if (valor <= 0) {
        printf("\n[ERRO] Valor invalido!\n");
        return;
    }

    if (banco_deposit(b, conta, valor)) {
        printf("\n[SUCESSO] Deposito realizado com sucesso!\n");
    } else {
        printf("\n[ERRO] Falha ao realizar deposito!\n");
    }
}

static void operacao_sacar(Banco* b) {
    if (!b) return;
    char conta[16];
    char valor_str[64];

    ler_string("Digite o numero da conta: ", conta, sizeof(conta));
    ler_string("Digite o valor a sacar: ", valor_str, sizeof(valor_str));

    double valor = atof(valor_str);
    if (valor <= 0) {
        printf("\n[ERRO] Valor invalido!\n");
        return;
    }

    if (banco_withdraw(b, conta, valor)) {
        printf("\n[SUCESSO] Saque realizado com sucesso!\n");
    } else {
        printf("\n[ERRO] Falha ao realizar saque!\n");
    }
}

static void operacao_consultar_saldo(Banco* b) {
    if (!b) return;
    char conta[16];
    double saldo;

    ler_string("Digite o numero da conta: ", conta, sizeof(conta));
    if (banco_verifysaldo(b, conta, &saldo)) {
        printf("\n[INFO] Saldo da conta %s: R$ %.2f\n", conta, saldo);
    } else {
        printf("\n[ERRO] Falha ao consultar saldo!\n");
    }
}

// ============================================================================
// FUNÇÃO PRINCIPAL
// ============================================================================

int main(void) {
    Banco b;
    banco_init(&b);

    if (!banco_loading(&b)) {
        fprintf(stderr, "[ERRO CRITICO] Falha ao carregar dados do banco\n");
        return EXIT_FAILURE;
    }

    printf("\n[INFO] Banco iniciado com sucesso!\n");

    for (;;) {
        int opcao = obter_opcao();

        switch (opcao) {
            case 1:
                operacao_abrir_conta(&b);
                break;
            case 2:
                operacao_encerrar_conta(&b);
                break;
            case 3:
                operacao_consultar_dados(&b);
                break;
            case 4:
                operacao_alterar_dados(&b);
                break;
            case 5:
                operacao_depositar(&b);
                break;
            case 6:
                operacao_sacar(&b);
                break;
            case 7:
                printf("\n[INFO] Listar por nome (nao implementado ainda)\n");
                break;
            case 8:
                printf("\n[INFO] Listar por conta (nao implementado ainda)\n");
                break;
            case 9:
                operacao_consultar_saldo(&b);
                break;
            case 0:
                printf("\n[INFO] Encerrando banco...\n");
                goto sair;
            default:
                printf("\n[ERRO] Opcao invalida! Tente novamente.\n");
                break;
        }
    }

sair:
    if (banco_save(&b)) {
        printf("[INFO] Dados salvos com sucesso!\n");
    } else {
        printf("[AVISO] Erro ao salvar dados!\n");
    }

    banco_free(&b);
    printf("[INFO] Banco finalizado.\n\n");
    return EXIT_SUCCESS;
}
