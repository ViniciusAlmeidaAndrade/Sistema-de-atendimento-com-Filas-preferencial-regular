# 🏦 Sistema de Atendimento com Filas (FIFO) Preferencial e Regular

## 📌 Visão Geral e Propósito

Este programa em linguagem C simula um sistema de atendimento ao cliente, como o encontrado em agências bancárias ou serviços públicos. O objetivo principal é gerenciar e priorizar clientes utilizando o princípio FIFO (First-In, First-Out), comum em filas.
A implementação utiliza duas Filas Encadeadas distintas: uma para clientes Regulares e outra para clientes Preferenciais (maiores de 60 anos), garantindo que as chamadas para atendimento se alternem entre as duas filas.

## ✨ Estrutura de Dados: Filas (Queues)

A estrutura de dados ideal para este cenário é a Fila (Queue), pois o primeiro cliente que chega é o primeiro a ser chamado para o atendimento.

### Estrutura de Dados (struct tipo_cliente)

Cada nó da fila armazena os seguintes dados do cliente:

| Campo | Tipo | Descrição |
|-------|------|-----------|
| senha | int | Número da senha de atendimento. |
| nome | char[100] | Nome do cliente. |
| nrconta | int | Número da conta/registro do cliente. |
| idade | int | Idade do cliente, usada para definir a prioridade. |
| anterior | struct tipo_cliente * | Ponteiro para o próximo cliente na fila. |

## 🔄 Lógica de Atendimento e Prioridade

- **Inserção (i)**: O cliente é direcionado para a fila Regular (idade ≤ 60) ou Preferencial (idade > 60). A inserção é sempre no fim da fila, mantendo a regra FIFO.
- **Chamada (p)**: A chamada ao próximo cliente segue um sistema de rodízio:
  - O programa utiliza um contador (cont) para alternar a remoção: uma vez da Fila Preferencial, uma vez da Fila Regular.
  - A remoção é sempre no início da fila, conforme a regra FIFO.

## 🛠️ Funcionalidades Principais (Menu)

O sistema opera com um menu simples e interativo:

| Comando | Descrição | Função na Fila |
|---------|-----------|-----------------|
| s | Sair | Encerra o programa. |
| i | Inserir novo cliente | ENQUEUE (Entrada) na fila Regular ou Preferencial, baseado na idade. |
| p | Chamar próximo cliente | DEQUEUE (Saída) alternado entre as filas. |
| f | Filas | Exibe o relatório de ambas as filas (Preferencial e Regular). |

## ⚙️ Como Compilar e Executar

### 1. Compilação

Salve o código como, por exemplo, atendimento_filas.c e compile usando o GCC:

```
gcc atendimento_filas.c -o atendimento
```

### 2. Execução

Execute o programa e utilize os comandos do menu para gerenciar o fluxo de clientes:

```
./atendimento
```

## 💻 Tecnologia Envolvida

- Linguagem: C
- Estrutura de Dados: Filas (Queue) implementadas via Lista Encadeada.
- Bibliotecas Padrão: stdio.h, stdlib.h, string.h, ctype.h