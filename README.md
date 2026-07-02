# UaiBank

Sistema de gerenciamento de usuários bancários via linha de comando, desenvolvido em C. Projeto da disciplina SSC0502 - Laboratório de Introdução à Ciência da Computação I, ICMC/USP.

## Equipe

- Gustavo Cestari Cassaro Mendes
- Rian E. M. Silva

## Sobre o projeto

O UaiBank é um CRUD bancário simples rodando inteiramente no terminal. O usuário interage por um menu numérico e o sistema mantém todos os registros em memória durante a execução, persistindo tudo em arquivo ao encerrar. Não existe limite de usuários cadastrados, já que a estrutura de dados é uma lista encadeada com alocação dinâmica, sem vetores de tamanho fixo.

As cinco operações exigidas pelo enunciado foram implementadas: inserção individual, inserção em lote, busca por ID, transferência entre contas e remoção por ID.

## Estrutura de dados

Cada usuário é representado por um nó de lista encadeada:

```c
typedef struct Usuario {
    int id;
    char nome[101];
    int idade;
    double saldo;
    struct Usuario *prox;
} Usuario;
```

Duas variáveis globais controlam o estado do sistema: `lista`, ponteiro para o primeiro nó, e `prox_id`, contador incremental que garante um ID único e crescente para cada novo usuário. A escolha por variáveis globais em vez de passar tudo por referência entre funções foi deliberada: como o programa tem execução única e todas as operações precisam acessar o mesmo estado, passar ponteiro por ponteiro em cada chamada só adicionaria verbosidade sem ganho real de isolamento.

## Funcionalidades

```
1 - Inserir usuario
2 - Inserir varios usuarios
3 - Buscar usuario por ID
4 - Transferencia entre usuarios
5 - Remover usuario por ID
0 - Salvar e sair
```

### Inserção (simples e em lote)
Formato de entrada: `nome, idade, saldo`. O parser localiza as duas últimas vírgulas da linha, o que permite nomes com vírgula interna, desde que idade e saldo continuem sendo os dois últimos campos numéricos. Validações: nome não pode ficar vazio após remover espaços à direita, idade não pode ser negativa e saldo inicial não pode ser negativo. Na inserção em lote, linhas inválidas são descartadas com aviso e não interrompem o processamento do restante.

### Busca por ID
Percorre a lista sequencialmente e, se encontrar o ID, exibe todos os campos do usuário (id, nome, idade e saldo), não só o saldo.

### Transferência entre usuários
Formato de entrada: `id_origem id_destino valor`. Ordem de validação: formato dos três campos, contas diferentes, existência de ambos os usuários, valor positivo e saldo suficiente na origem. O sistema só debita e credita depois de passar por todas as checagens.

### Remoção por ID
Percorre a lista mantendo ponteiro anterior e atual. Ao encontrar o ID, desvincula o nó da cadeia e libera a memória com `free()`. Caso especial tratado à parte: remoção do primeiro nó da lista.

## Persistência

Os dados são salvos em `dados/example.txt`, no formato `nome, idade, saldo`, um registro por linha, sem cabeçalho. A gravação acontece uma única vez, ao encerrar o programa (opção 0), e não a cada operação. Como a sessão é interativa e os dados ficam íntegros em memória durante toda a execução, gravar o arquivo inteiro a cada comando gera escrita redundante sem benefício real; concentrar a gravação no encerramento garante que o arquivo final reflita o estado consistente de toda a sessão.

## Decisões técnicas

- **Feedback constante:** depois de cada operação do menu, o sistema reimprime o estado completo da lista de usuários, permitindo acompanhar o resultado de cada comando em tempo real.
- **Leitura segura de inteiros:** em vez de `scanf()` direto, a função `ler_int()` usa `fgets()` seguido de `sscanf()`, evitando que entradas inválidas deixem lixo no buffer de entrada e quebrem as leituras seguintes.
- **Compatibilidade multiplataforma:** a criação da pasta `dados/` usa uma macro condicional (`_mkdir` no Windows, `mkdir` em sistemas Unix), então o programa compila e roda nos dois ambientes sem ajuste manual.

## Como compilar e rodar

```bash
gcc uaiBank.c -o uaibank
./uaibank
```

O programa cria a pasta `dados/` automaticamente na primeira gravação, caso ela não exista.

## Exemplo de uso

```
--- UaiBank ---
1 - Inserir usuario
2 - Inserir varios usuarios
3 - Buscar usuario por ID
4 - Transferencia entre usuarios
5 - Remover usuario por ID
0 - Salvar e sair
Sua opcao: 1

Digite: Nome, idade, saldo
Ana Silva, 30, 1500
Usuario inserido com id 1.

example.txt
1 - Ana Silva, 30, R$1500.00
```

Arquivo gerado ao final (`dados/example.txt`):

```
Ana Silva, 30, 1500.00
```
