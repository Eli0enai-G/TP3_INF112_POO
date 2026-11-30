# 🎤 Mostra UFV - Programação do Auditório (TP3)

![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![UFV](https://img.shields.io/badge/UFV-INF_112-red?style=for-the-badge)
![TP](https://img.shields.io/badge/Trabalho_Prático-3-success?style=for-the-badge)

Trabalho prático da disciplina **INF 112 - Programação II**, da **Universidade Federal de Viçosa (UFV)**.

A Mostra Universitária está chegando, o auditório tem tempo limitado e tem mais palestra do que cabe nele. O programa, feito em **C++** para rodar no terminal, escolhe quais palestras apresentar para juntar **o maior público possível** sem estourar o tempo. E nada de palestra pela metade: ou entra inteira, ou fica de fora.

**Aluno(a):** (preencher nome e matrícula)

---

## 🧠 Qual é a diferença entre as duas soluções?

As duas montam uma **árvore binária de decisões** na memória. Em cada nível, a pergunta é: *essa palestra entra ou não?* O filho esquerdo significa "entra" e o direito, "não entra". Cada nó guarda o tempo e o público somados desde a raiz.

As duas chegam na mesma resposta. O que muda é o trabalho para chegar lá:

1. **Força bruta (`solucao1`):**
   * Monta a árvore **completa**, sem olhar o tempo. São sempre `2^(n+1) - 1` nós.
   * Só depois, nas folhas, vê quais programações cabem no auditório.
2. **Backtracking (`solucao2`):**
   * Confere o tempo **enquanto constrói**. Se a palestra não cabe, nem cria aquele ramo.
   * Segue o padrão da disciplina:
     * **Escolher:** soma a duração da palestra ao tempo atual.
     * **Verificar:** passou do limite? O filho esquerdo continua `nullptr`.
     * **Explorar:** coube? Cria o filho esquerdo e desce por ele.
     * **Desescolher:** volta para o nó atual e cria o filho direito. Não precisa subtrair nada, porque o tempo do pai nunca foi alterado.
   * Dá para podar sem medo: as durações são todas positivas, então um caminho que já estourou não volta a caber.

No arquivo de exemplo da mostra (15 palestras e 120 minutos), a diferença fica assim:

| Solução | Nós criados | Público | Tempo usado |
|---|---|---|---|
| Força bruta | 65.535 | 525 | 120 min |
| Backtracking | 9.922 | 525 | 120 min |

Se todas as palestras couberem juntas, não há o que podar e as duas criam a mesma quantidade de nós.

---

## 🏆 Como a melhor programação é escolhida

* A árvore é percorrida em **pré-ordem**: primeiro a esquerda, depois a direita.
* A melhor solução só muda quando o público é **maior** (`>`, e não `>=`). Assim, no empate, vale a primeira folha encontrada, como o enunciado pede.
* O caminho atual fica no vetor `_escolha_atual`: `push_back` antes de descer pela esquerda e `pop_back` na volta.
* Folha é todo nó que está no **nível `n`**. Só olhar os ponteiros não basta, porque na árvore podada um nó do meio pode estar sem o filho esquerdo.
* A busca passa uma vez em cada nó. No pior caso, o tempo de execução cresce na ordem de `2^n`, e a recursão chega a no máximo `n + 1` chamadas empilhadas.

---

## 💾 Gerenciamento de memória

* O `new No` aparece **em um lugar só** (`ArvoreDecisao::criar_no`), que também conta os nós.
* Todo nó é ligado ao pai (ou vira a raiz) logo depois de criado.
* Para liberar tudo, basta `delete _raiz`. O destrutor `No::~No()` apaga os dois filhos, que apagam os deles, e assim por diante. É uma **recursão em pós-ordem**, que para nos ponteiros nulos, já que `delete` em `nullptr` não faz nada.
* A árvore é um objeto na pilha, criado dentro do `try` (**RAII**). Se der erro depois de ela pronta, como ao abrir o arquivo de saída, o destrutor roda antes de chegar no `catch`.
* Os arquivos são fechados pelos destrutores de `ifstream` e `ofstream`.
* Os nós e as árvores nunca são copiados. Uma cópia dividiria os mesmos ponteiros e causaria liberação dupla.

---

## ⚠️ Tratamento de exceções

Quem encontra o erro só faz o `throw`. Quem captura é a `main`, que mostra a mensagem no `cerr` e retorna 1.

| O que deu errado | Exceção | Mensagem |
|---|---|---|
| Número de argumentos diferente de 3 | `std::invalid_argument` | `Uso: ./solucao1 <palestras> <saida>` |
| Não abriu a entrada ou a saída | `ArquivoException` | `Erro: nao foi possivel abrir o arquivo <nome>` |
| Conteúdo da entrada inválido | `EntradaInvalidaException` | `Erro: arquivo de entrada invalido` |

As duas exceções criadas no projeto herdam de `std::runtime_error`. Como `what()` é virtual, um único `catch (const std::exception &e)` dá conta de todas. Na `solucao2`, a mensagem de uso mostra `./solucao2`.

---

## 📄 Arquivos de entrada e saída

### Entrada

A primeira linha tem o número de palestras (de 1 a 15) e o tempo disponível (de 1 a 1000 minutos). Depois vem uma palestra por linha: nome sem espaços, duração e público, os dois maiores que zero.

```text
3 60
Robotica 30 120
JogosDigitais 20 90
InteligenciaArtificial 40 150
```

### Saída

Público total, tempo total, palestras escolhidas e número de nós criados. Para a entrada acima, com a `solucao2`:

```text
240
60
JogosDigitais InteligenciaArtificial
Nos criados: 13
```

Se nenhuma palestra couber, a terceira linha fica vazia.

### Alguns detalhes

* Valores como `2.5` ou `120abc` são considerados inválidos. Como o `>>` leria só o começo do número, o programa confere se depois dele vem um espaço, uma quebra de linha ou o fim do arquivo.
* O que vier depois das `n` palestras é ignorado.
* Os totais usam `long long` para não estourar com valores muito grandes.
* A saída só é aberta depois que a entrada foi validada e o problema resolvido. Assim, uma entrada inválida não apaga um arquivo que já existia.

---

## 🏛️ Estrutura do projeto

```text
.
├── Palestra.h / .cpp         # Nome, duração e público de uma palestra
├── Entrada.h / .cpp          # Leitura e validação do arquivo de entrada
├── No.h / .cpp               # Nó da árvore (o destrutor libera os filhos)
├── ArvoreDecisao.h / .cpp    # Classe abstrata com o que as soluções têm em comum
├── ForcaBruta.h / .cpp       # Construção da árvore completa
├── Backtracking.h / .cpp     # Construção da árvore com poda
├── Saida.h / .cpp            # Gravação do resultado
├── Excecoes.h / .cpp         # ArquivoException e EntradaInvalidaException
├── solucao1.cpp              # main da força bruta
├── solucao2.cpp              # main do backtracking
└── README.md
```

### Como as classes se relacionam

* **Herança:** `ForcaBruta` e `Backtracking` são uma `ArvoreDecisao`.
* **Polimorfismo:** cada uma implementa do seu jeito `construir()` e `folha_viavel()`. O resto (criar e contar nós, buscar a melhor folha e liberar a memória) fica na classe base.
* **Donos da memória:** a `ArvoreDecisao` é responsável pela raiz, e cada `No` é responsável pelos seus filhos.
* **Consulta:** a `ArvoreDecisao` usa a `Entrada` por referência, sem ser dona dela.
* **Composição:** a `Entrada` tem um `vector<Palestra>`.

---

## 🛠️ Como compilar, executar e testar

### Pré-requisito

* Compilador `g++` com suporte a C++11 ou superior.

### Compilação

Dentro da pasta do projeto:

```bash
# Força bruta
g++ -std=c++11 -Wall -Wextra solucao1.cpp ForcaBruta.cpp ArvoreDecisao.cpp Entrada.cpp Excecoes.cpp No.cpp Palestra.cpp Saida.cpp -o solucao1

# Backtracking
g++ -std=c++11 -Wall -Wextra solucao2.cpp Backtracking.cpp ArvoreDecisao.cpp Entrada.cpp Excecoes.cpp No.cpp Palestra.cpp Saida.cpp -o solucao2
```

> Não use `g++ *.cpp`: o projeto tem duas funções `main`, uma para cada solução.

### Execução

```bash
./solucao1 <palestras> <saida>
./solucao2 <palestras> <saida>
```

### Teste de vazamento

```bash
valgrind --leak-check=full --show-leak-kinds=all ./solucao2 <palestras> <saida>
```

Se estiver tudo certo, aparece `All heap blocks were freed -- no leaks are possible`.

---
*Trabalho Prático 3 - INF 112, Universidade Federal de Viçosa (UFV).*
