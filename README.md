-----
Programa de Criptografia/Descriptografia
-----

### Visão Geral

Este projeto é um programa em C que permite criptografar e descriptografar mensagens utilizando duas cifras clássicas: a **Cifra de César** e a **Cifra de Vigenère**. Ele oferece flexibilidade para entrada de texto, seja digitando diretamente no console ou lendo o conteúdo de um arquivo `.txt`. É uma ferramenta simples e eficaz para entender os fundamentos da criptografia simétrica.

### Recursos

  * **Cifra de César:** Criptografia e descriptografia baseada em um deslocamento numérico.
  * **Cifra de Vigenère:** Criptografia e descriptografia utilizando uma palavra-chave alfabética.
  * **Múltiplas Entradas:** Opção de inserir a mensagem diretamente ou carregar de um arquivo `.txt`.
  * **Interface Interativa:** Menu simples e intuitivo para navegação e escolha das opções.
  * **Tratamento de Erros:** Validações básicas para entrada do usuário e nome de arquivos.

-----
### Exemplos de Uso

Ao executar o programa, você será guiado por um menu interativo.

**Menu Principal:**

```
--- Menu Principal ---
1 - Criptografar mensagem
2 - Descriptografar mensagem
3 - Sair
Escolha:
```

**Exemplo de Criptografia com Cifra de César (digitando texto):**

1.  Escolha `1` (Criptografar).
2.  Escolha `1` (Cifra de César).
3.  Escolha `1` (Digitar mensagem).
4.  Digite sua mensagem (ex: `HELLO WORLD`).
5.  Digite a chave numérica (ex: `3`).
6.  O programa exibirá a mensagem cifrada (`KHOOR ZRUOG`).

**Exemplo de Descriptografia com Cifra de Vigenère (lendo de arquivo):**

1.  Crie um arquivo `.txt` (ex: `mensagem_cifrada.txt`) com o texto cifrado (ex: `RIJVS GUDLR`).
2.  Escolha `2` (Descriptografar).
3.  Escolha `2` (Cifra de Vigenère).
4.  Escolha `2` (Ler de arquivo).
5.  Digite o nome do arquivo (ex: `mensagem_cifrada.txt`).
6.  Digite a chave alfabética (ex: `KEY`).
7.  O programa exibirá a mensagem decifrada (`HELLO WORLD`).

-----

### Estrutura do Código

O projeto está organizado em funções para facilitar a manutenção e legibilidade:

  * `contemApenasLetras(const char *texto)`: Verifica se uma string contém apenas caracteres alfabéticos.
  * `aplicarCifraCesar(char *textoOriginal, int chaveNumerica, bool deveCriptografar)`: Aplica a lógica da Cifra de César.
  * `aplicarCifraVigenere(char *textoOriginal, const char *chaveTexto, bool deveCriptografar)`: Aplica a lógica da Cifra de Vigenère.
  * `lerEPrepararTextoDoArquivo(char *bufferTexto, size_t tamanhoBuffer)`: Lê o conteúdo de um arquivo `.txt`, removendo quebras de linha e normalizando espaços.
  * `main()`: Contém o loop principal do menu e gerencia o fluxo do programa.

-----

### Autor

  * **Leonardo Pissolati**

-----

### Licença e Observações
    Devido a complexidade da manipulção de arquivos para esse código específico, necessitei da ajuda do ChatGPT para que eu    conseguisse apresentar o trabalho conforme você pediu, então as funções de leitura e armazenamento de texto do arquivo apresentam algumas funcionalidades que auxiliam no bom funcionamento do programa e que não foram vistas em sala.
    

-----
