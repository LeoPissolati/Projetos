# Cifras clássicas em C

Programa de terminal para cifrar e decifrar texto com **César** ou **Vigenère**. Foi criado como exercício de manipulação de strings, modularização e leitura de arquivos em C. As duas cifras são históricas e servem para fins didáticos.

## Compilar e executar

No terminal de uma máquina com compilador C, a partir da raiz do repositório, execute:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic projectC.c -o cifras
./cifras
```

O menu permite cifrar, decifrar ou sair. Escolha uma cifra e informe o deslocamento de César ou a chave alfabética de Vigenère. O programa aceita texto digitado no terminal ou lido de um arquivo de texto.

[Ver código-fonte](../projectC.c)
