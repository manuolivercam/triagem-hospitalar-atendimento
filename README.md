# Priorização de atendimento hospitalar 🏥⚕️

Este repositório contém a solução do **Segundo Exercício de Programação (EP2)** da disciplina **ACH2002 - Introdução à Análise de Algoritmos** (2025), ministrada na **Escola de Artes, Ciências e Humanidades da Universidade de São Paulo (EACH-USP)**.

O projeto consiste em um sistema simulador em linguagem C projetado para gerenciar e organizar uma fila de triagem hospitalar de forma eficiente, balanceando gravidade clínica e direitos de preferência por lei.

---

## 📋 O Problema

A partir de um arquivo de entrada no formato `.csv` contendo a listagem de pacientes (cor de triagem, categoria preferencial e tempo de espera atual), o programa deve realizar três tarefas principais:

1. **Atualizar as prioridades (Escalonamento)**: Identificar e promover os pacientes cujo tempo limite de espera seguro para sua condição clínica foi ultrapassado.
2. **Ordenar a fila principal**: Estruturar os registros em ordem decrescente de gravidade clínica com base no protocolo de cores (`Vermelho > Laranja > Amarelo > Verde > Azul`).
3. **Resolver empates por múltiplos critérios**: Aplicar regras restritas de desempate baseadas puramente em tempo para casos graves, ou combinando status preferencial e tempo para casos urgentes/não graves.

---

## 🛠️ Tecnologias e conceitos utilizados

* **Linguagem C**: Implementação limpa e robusta utilizando estruturas (`struct`), alocação dinâmica de memória (`malloc`/`realloc`) e manipulação de arquivos.
* **Algoritmo de Ordenação Estável (Merge Sort)**: Utilização do *Merge Sort* para garantir que a ordenação respeite estritamente a estabilidade exigida pelos múltiplos critérios e subcritérios de desempate da fila.
* **Manipulação de Strings e Arquivos (CSV Parser)**: Varredura de dados delimitados por vírgulas (`strtok`) e tratamento manual de strings para remoção de espaços em branco em excesso (`isspace`/`memmove`).

---

## 🚀 Como compilar e executar

Certifique-se de ter um compilador GCC instalado no seu ambiente.

### 1. Compilação
No terminal, execute o comando para compilar o código:
```bash
gcc ep2_iaa.c -o EP2
