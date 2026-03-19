# 🧩 Quadrantes Maximais

Este projeto implementa, em linguagem C, um algoritmo baseado em **recursão e divisão e conquista** para identificar e contar **quadrantes maximais** em uma imagem binária (preto e branco).

O trabalho foi desenvolvido para a disciplina **Introdução à Análise de Algoritmos (USP)**.

---

## 📖 Descrição do Problema

Uma imagem preto e branco pode ser representada como uma matriz NxN contendo apenas:

- `0` → pixel preto  
- `1` → pixel branco  

O objetivo é dividir recursivamente a matriz em quadrantes e contar quantos são:

- Totalmente brancos
- Totalmente pretos

Um quadrante é considerado **maximal** quando:
- Todos os seus pixels têm a mesma cor
- E ele **não pode ser expandido** para um quadrante maior com a mesma propriedade

Cada pixel deve ser acessado **apenas uma vez**.

---

## 🧠 Estratégia Utilizada

O algoritmo utiliza:

- **Divisão e conquista**
- **Recursão**

### ⚙️ Funcionamento:

1. Divide a matriz em 4 quadrantes
2. Resolve recursivamente cada subquadrante
3. Verifica se os 4 quadrantes possuem a mesma cor:
   - Se sim → junta em um quadrante maior (maximal)
   - Se não → mantém separados
4. Conta os quadrantes por tamanho

---

## 🛠️ Como Compilar

Use o GCC:

```bash
gcc -o ep1 ep1_QuadrantesMaximais.c
./ep1 N arquivo.txt
```
- **N** é o tamanho da matriz (potência de 2, até 1024)
- **arquivo.txt** contém a matriz de entrada

## 📄 Exemplo

```bash
./ep1 16 entrada3.txt
```

## 📄 Formato do Arquivo de Entrada

O arquivo deve conter:
- N linhas
- Cada linha com N dígitos (0 ou 1)
- Sem espaços

```bash
0000
0110
0110
0000
```

## 📄 Saída do Programa

O programa gera um arquivo:

```bash
saida.txt
```

Formato de cada linha:
- **NxN brancos pretos**

Exemplo de saída (entrada3.txt):

```bash
16x16 0 1
8x8 0 0
4x4 0 0
2x2 0 0
1x1 0 0
```