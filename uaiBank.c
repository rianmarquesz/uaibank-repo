#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <direct.h>
    #define MKDIR(p) _mkdir(p)
#else
    #include <sys/stat.h>
    #define MKDIR(p) mkdir(p, 0755)
#endif

#define maxNome 101
#define ARQUIVO "dados/example.txt"

typedef struct Usuario{
    int id;
    char nome[maxNome];
    int idade;
    double saldo;
    struct Usuario *prox;
}Usuario;

static Usuario *lista = NULL;
static int prox_id = 1;

Usuario *criar_usuario(const char *nome, int idade, double saldo);
void inserir_na_lista(Usuario *u);
Usuario *buscar_por_id(int id);
int parse_usuario(const char *linha, char nome[maxNome], int *idade, double *saldo);
int ler_int(const char *prompt, int *out);
void inserir_um();
void inserir_varios();
void buscar();
void listar_todos();
void transferir();
void remover();
void salvar_arquivo();
void liberar_lista();

int ler_int(const char *prompt, int *out){
    char buf[64];
    printf("%s", prompt);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    if (!strchr(buf, '\n')){
        int c; while ((c = getchar()) != '\n' && c != EOF);
    }
    return sscanf(buf, "%d", out) == 1;
}

int main(){

    int op;
    do{
        printf("\n--- UaiBank ---\n");
        printf("1 - Inserir usuario\n");
        printf("2 - Inserir varios usuarios\n");
        printf("3 - Buscar usuario por ID\n");
        printf("4 - Transferencia entre usuarios\n");
        printf("5 - Remover usuario por ID\n");
        //printf("6 - Listar todos os usuarios\n");
        printf("0 - Salvar e sair\n");

        if (!ler_int("Sua opcao: ", &op)){
            printf("\nOpcao invalida.\n");
            op = -1;
            printf("\n");
            listar_todos();
            continue;
        }
        printf("\n");

        switch(op){
            case 1: inserir_um();
                break;
            case 2: inserir_varios();
                break;
            case 3: buscar();
                break;
            case 4: transferir();
                break;
            case 5: remover();
                break;
            //case 6: listar_todos();
            //    break;
            case 0:
                break;
            default: printf("Opcao invalida.\n");
        }
    printf("\n");
    listar_todos();
    }while(op != 0);

    salvar_arquivo();
    liberar_lista();
    return 0;
}

Usuario *criar_usuario(const char *nome, int idade, double saldo){

    Usuario *u = (Usuario *) malloc(sizeof(Usuario));
    u->id = prox_id++;
    strncpy(u->nome, nome, maxNome - 1);
    u->nome[maxNome - 1] = '\0';
    u->idade = idade;
    u->saldo = saldo;
    u->prox = NULL;
    return u;
}

void inserir_na_lista(Usuario *u){
    if (lista == NULL){
        lista = u;
        return;
    }
    Usuario *cur = lista;
    while(cur->prox != NULL){
        cur = cur->prox;
    }
    cur->prox = u;
}

Usuario *buscar_por_id(int id){
    Usuario *cur = lista;
    while (cur != NULL) {
        if (cur->id == id){
            return cur;
        }
        cur = cur->prox;
    }
    return NULL;
}

int parse_usuario(const char *linha, char nome[maxNome], int *idade, double *saldo){

    const char *ult1 = NULL, *ult2 = NULL, *tmp = linha;

    while ((tmp = strchr(tmp, ',')) != NULL){
            ult2 = ult1; ult1 = tmp; tmp++;
    }
    if (ult1 == NULL || ult2 == NULL){
        return 0;
    }

    size_t len = (size_t)(ult2 - linha);
    if (len == 0 || len >= maxNome){
        return 0;
    }
    strncpy(nome, linha, len);
    nome[len] = '\0';

    int i = (int)strlen(nome) - 1;
    while (i >= 0 && nome[i] == ' '){
        nome[i--] = '\0';
    }

    if (strlen(nome) == 0){
        printf("Erro: nome nao pode ser vazio.\n");
        return 0;
    }

    if (sscanf(ult2 + 1, " %d", idade) != 1){
        return 0;
    }
    if (sscanf(ult1 + 1, " %lf", saldo) != 1){
        return 0;
    }
    if (*idade < 0) {
        printf("Erro: A idade nao pode ser negativa.\n");
        return 0;
    }
    if (*saldo < 0) {
        printf("Erro: O saldo inicial nao pode ser negativo.\n");
        return 0;
    }
    return 1;
}

void inserir_um(){
    char linha[256];
    printf("Digite: Nome, idade, saldo\n");
    fgets(linha, sizeof(linha), stdin);

    if (!strchr(linha, '\n')){
        int c; while ((c = getchar()) != '\n' && c != EOF);
    }
    linha[strcspn(linha, "\n")] = '\0';

    char nome[maxNome];
    int idade;
    double saldo;

    if (!parse_usuario(linha, nome, &idade, &saldo)) {
        printf("Formato invalido.\n");
        return;
    }
    Usuario *u = criar_usuario(nome, idade, saldo);
    inserir_na_lista(u);
    printf("Usuario inserido com id %d.\n", u->id);
}

void inserir_varios(){
    int qtd;

    if (!ler_int("Quantos usuarios? ", &qtd) || qtd <= 0){
        printf("Quantidade invalida.\n");
        return;
    }

    int id_inicio = prox_id;
    int id_fim = -1;

    for (int i = 0; i < qtd; i++) {
        char linha[256];
        printf("Usuario %d - Digite: Nome, idade, saldo\n", i + 1);
        fgets(linha, sizeof(linha), stdin);

        if (!strchr(linha, '\n')){
            int c; while ((c = getchar()) != '\n' && c != EOF);
        }
        linha[strcspn(linha, "\n")] = '\0';

        char nome[maxNome];
        int idade;
        double saldo;

        if (!parse_usuario(linha, nome, &idade, &saldo)) {
            printf("Formato invalido, linha ignorada.\n");
            continue;
        }
        Usuario *u = criar_usuario(nome, idade, saldo);
        inserir_na_lista(u);
        id_fim = u->id;
    }
    if (id_fim == -1){
        return;
    }
    if (id_inicio == id_fim)
        printf("Usuario inserido com id %d.\n", id_inicio);
    else
        printf("Usuarios inseridos com ids %d a %d.\n", id_inicio, id_fim);
}

void buscar(){
    int id;

    if (!ler_int("ID do usuario: ", &id)){
        printf("ID invalido.\n");
        return;
    }

    Usuario *u = buscar_por_id(id);
    if (u == NULL) {
        printf("Erro: Usuario %d nao encontrado.\n", id);
    } else {
        printf("ID: %d\n", u->id);
        printf("Nome: %s\n", u->nome);
        printf("Idade: %d\n", u->idade);
        printf("Saldo: R$%.2f\n", u->saldo);
    }
}

void listar_todos(){
    if (lista == NULL) {
        printf("Nenhum usuario cadastrado.\n");
        return;
    }
    //printf("%-5s %-30s %-8s %s\n", "ID", "Nome", "Idade", "Saldo");
    //printf("------------------------------------------------------------\n");
    Usuario *cur = lista;
    printf("example.txt\n");
    while (cur != NULL) {
        printf("%d - %s, %d, R$%.2f\n", cur->id, cur->nome, cur->idade, cur->saldo);
        cur = cur->prox;
    }
}

void transferir(){
    char buf[128];
    int id_orig, id_dest;
    double valor;

    printf("ID origem, ID destino e valor (ex: 1 2 50.00): ");
    if (!fgets(buf, sizeof(buf), stdin)){
        printf("Erro de leitura.\n");
        return;
    }

    if (!strchr(buf, '\n')){
        int c; while ((c = getchar()) != '\n' && c != EOF);
    }

    if (sscanf(buf, "%d %d %lf", &id_orig, &id_dest, &valor) != 3){
        printf("Formato invalido.\n");
        return;
    }

    if (id_orig == id_dest){
        printf("Erro: transferencia para a mesma conta nao e permitida.\n");
        return;
    }

    Usuario *origem  = buscar_por_id(id_orig);
    Usuario *destino = buscar_por_id(id_dest);

    if(origem == NULL){
        printf("Erro: Usuario %d nao encontrado.\n", id_orig);
        return;
    }
    if(destino == NULL){
        printf("Erro: Usuario %d nao encontrado.\n", id_dest);
        return;
    }
    if(valor <= 0){
        printf("Erro: valor invalido.\n");
        return;
    }
    if(origem->saldo < valor){
        printf("Erro: saldo insuficiente.\n");
        return;
    }
    if (valor < 0.01) {
        printf("Erro: O valor minimo para transferencia e R$ 0.01.\n");
        return;
    }

    origem->saldo  -= valor;
    destino->saldo += valor;
    printf("Transferencia de R$%.2f realizada com sucesso.\n", valor);
    printf("Novo saldo de %s: R$%.2f\n", origem->nome, origem->saldo);
    printf("Novo saldo de %s: R$%.2f\n", destino->nome, destino->saldo);
}

void remover(){
    int id;

    if (!ler_int("ID do usuario: ", &id)){
        printf("ID invalido.\n");
        return;
    }

    if(lista == NULL){
        printf("Erro: Usuario %d nao encontrado.\n", id);
        return;
    }

    if(lista->id == id){
        Usuario *tmp = lista;
        lista = lista->prox;
        free(tmp);
        printf("Usuario %d removido com sucesso.\n", id);
        return;
    }

    Usuario *ant = lista, *cur = lista->prox;
    while(cur != NULL){
        if(cur->id == id){
            ant->prox = cur->prox;
            free(cur);
            printf("Usuario %d removido com sucesso.\n", id);
            return;
        }
        ant = cur;
        cur = cur->prox;
    }
    printf("Erro: Usuario %d nao encontrado.\n", id);
}

void salvar_arquivo(){
    MKDIR("dados");
    FILE *f = fopen(ARQUIVO, "w");
    if(f == NULL){
        printf("Erro ao salvar arquivo.\n");
        return;
    }
    Usuario *cur = lista;
    while(cur != NULL){
        fprintf(f, "%s, %d, %.2f\n", cur->nome, cur->idade, cur->saldo);
        cur = cur->prox;
    }
    fclose(f);
    printf("Dados salvos em %s\n", ARQUIVO);
}

void liberar_lista(){
    Usuario *cur = lista;
    while(cur != NULL){
        Usuario *tmp = cur;
        cur = cur->prox;
        free(tmp);
    }
    lista = NULL;
}
