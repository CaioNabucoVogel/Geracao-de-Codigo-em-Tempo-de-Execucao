# Geracao-de-Codigo-em-Tempo-de-Execucao

# Objetivo
Implementar uma função em C (cria_func) capaz de gerar dinamicamente novas funções a partir de uma função original, permitindo a customização de parâmetros com diferentes tipos de origem (FIX, PARAM, IND) e tipos de valor (inteiro ou ponteiro).

# Contexto dos Testes

O projeto foi validado com seis cenários de teste que abrangem:

Operações aritméticas simples (adição, multiplicação)
Manipulação de strings (concatenação, comparação de prefixos)
Operações com vetores (multiplicação escalar)
Combinações de parâmetros mistos (indireto, fixo e param)

# Funcionamento da Implementação

## A função cria_func recebe:

Um ponteiro para a função original (f)
Uma descrição dos parâmetros (DescParam params[])
O número de parâmetros (n)
Um buffer para armazenar o código gerado (codigo[])

## O código gerado segue a estrutura:

Prólogo da função (push %rbp; mov %rsp, %rbp)
Carregamento do endereço da função original em %rax
Preparação dos parâmetros conforme especificação:
////////////////////////////////////////////////
FIX: Insere valores constantes nos registradores
PARAM: Repassa parâmetros recebidos
IND: Acessa valores através de ponteiros indiretos
////////////////////////////////////////////////
Chamada à função original (call *%rax)
Epílogo (leave; ret)

# Conclusão
O projeto demonstra a capacidade de gerar código executável em tempo de execução, permitindo a criação flexível de funções especializadas a partir de funções genéricas, com suporte a diferentes modos de passagem de parâmetros e tipos de dados.
