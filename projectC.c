/*
 * Programa de Criptografia/Descriptografia
 * Autor: Leonardo Pissolati
 *
 * Descrição: Implementa as cifras de César e Vigenère para codificar/decodificar mensagens,
 * com opção de entrada via texto digitado ou arquivo .txt
 *
 * Requer: Mensagem a ser codificada/descriptografada, ou arquivo .txt, e a palavra chave da
 * referente a Cifra selecionada
 *
 * Assegura: Codificação/Decodificação do texto ou arquivo
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define ALPHABET_SIZE 26 // Tamanho do alfabeto (para cifras)

// Verifica se a string contém apenas letras
bool contemApenasLetras(const char *texto) {
    for (int indice = 0; texto[indice] != '\0'; indice++) {
        if (!isalpha(texto[indice])) {
            return false;
        }
    }
    return true;
}

// Cifra de César (criptografa/descriptografa)
void aplicarCifraCesar(char *textoOriginal, int chaveNumerica, bool deveCriptografar) {
    chaveNumerica = (chaveNumerica % ALPHABET_SIZE + ALPHABET_SIZE) % ALPHABET_SIZE; // Normaliza a chave
    if (!deveCriptografar) {
        chaveNumerica = ALPHABET_SIZE - chaveNumerica; // Inverte para descriptografia
    }

    for (int indiceCaractere = 0; textoOriginal[indiceCaractere] != '\0'; indiceCaractere++) {
        if (isalpha(textoOriginal[indiceCaractere])) {
            char baseAlfabeto = islower(textoOriginal[indiceCaractere]) ? 'a' : 'A';
            textoOriginal[indiceCaractere] = (textoOriginal[indiceCaractere] - baseAlfabeto + chaveNumerica) % ALPHABET_SIZE + baseAlfabeto;
        }
    }
}

// Cifra de Vigenère (criptografa/descriptografa)
void aplicarCifraVigenere(char *textoOriginal, const char *chaveTexto, bool deveCriptografar) {
    int tamanhoTexto = strlen(textoOriginal);
    int tamanhoChave = strlen(chaveTexto);

    for (int indiceTexto = 0, indiceChave = 0; indiceTexto < tamanhoTexto; indiceTexto++) {
        if (isalpha(textoOriginal[indiceTexto])) {
            bool ehMaiusculo = isupper(textoOriginal[indiceTexto]);
            char letraOriginal = tolower(textoOriginal[indiceTexto]);
            char letraChave = tolower(chaveTexto[indiceChave % tamanhoChave]);

            int deslocamento = letraChave - 'a';
            if (!deveCriptografar) {
                deslocamento = (ALPHABET_SIZE - deslocamento) % ALPHABET_SIZE;
            }

            char letraCifrada = (letraOriginal - 'a' + deslocamento + ALPHABET_SIZE) % ALPHABET_SIZE + 'a';
            textoOriginal[indiceTexto] = ehMaiusculo ? toupper(letraCifrada) : letraCifrada;
            indiceChave++;
        }
    }
}

// Lê todo o conteúdo de um arquivo, removendo quebras de linha e normalizando espaços
bool lerEPrepararTextoDoArquivo(char *bufferTexto, size_t tamanhoBuffer) {
    char nomeArquivo[256];
    printf("Digite o nome do arquivo (.txt): ");
    if (!fgets(nomeArquivo, sizeof(nomeArquivo), stdin)) {
        fprintf(stderr, "Erro ao ler o nome do arquivo.\n");
        return false;
    }
    nomeArquivo[strcspn(nomeArquivo, "\n")] = '\0';

    FILE *arquivo = fopen(nomeArquivo, "r");
    if (!arquivo) {
        printf("Erro ao abrir o arquivo '%s'! Verifique se ele existe e o nome está correto.\n", nomeArquivo);
        return false;
    }

    // Usar um buffer temporário para ler o arquivo caractere por caractere
    // e processar a normalização de espaços e quebras de linha.
    char tempCharBuffer[2];
    char *ptrDestino = bufferTexto;
    size_t espacoRestante = tamanhoBuffer - 1; // Deixa espaço para o NULL

    while (espacoRestante > 0 && fgets(tempCharBuffer, sizeof(tempCharBuffer), arquivo) != NULL) {
        char caractereAtual = tempCharBuffer[0];

        if (caractereAtual == '\n' || caractereAtual == '\r') {
            // Se o caractere anterior não foi um espaço, adicione um.
            // Isso evita múltiplos espaços para quebras de linha consecutivas.
            if (ptrDestino > bufferTexto && *(ptrDestino - 1) != ' ') {
                *ptrDestino++ = ' ';
                espacoRestante--;
            }
        } else {
            *ptrDestino++ = caractereAtual;
            espacoRestante--;
        }
    }
    *ptrDestino = '\0'; // Garante terminação nula do buffer de destino

    fclose(arquivo);
    return true;
}

int main() {
    int opcaoMenu;

    do {
        printf("\n--- Menu Principal ---\n"
                       "1 - Criptografar mensagem\n"
                       "2 - Descriptografar mensagem\n"
                       "3 - Sair\n"
                       "Escolha: ");
        if (scanf("%d", &opcaoMenu) != 1) {
            while (getchar() != '\n'); // Limpa o buffer de entrada
            printf("Entrada inválida! Por favor, digite um número.\n");
            continue;
        }
        while (getchar() != '\n'); // Limpa o restante da linha

        switch (opcaoMenu) {
            case 1: // Criptografar
            case 2: { // Descriptografar
                bool modoCriptografia = (opcaoMenu == 1);
                int tipoCifra;
                char textoProcessado[1024] = {0}; // Inicializa com zeros
                char chaveCriptografica[256] = {0}; // Inicializa com zeros

                printf("\n--- Escolha a Cifra ---\n"
                               "1 - Cifra de César\n"
                               "2 - Cifra de Vigenère\n"
                               "Opção: ");
                if (scanf("%d", &tipoCifra) != 1) {
                    while (getchar() != '\n');
                    printf("Opção inválida! Por favor, digite um número.\n");
                    continue;
                }
                while (getchar() != '\n');

                printf("\n--- Método de Entrada ---\n"
                               "1 - Digitar mensagem\n"
                               "2 - Ler de arquivo\n"
                               "Opção: ");
                int metodoEntrada;
                if (scanf("%d", &metodoEntrada) != 1) {
                    while (getchar() != '\n');
                    printf("Opção inválida! Por favor, digite um número.\n");
                    continue;
                }
                while (getchar() != '\n');

                if (metodoEntrada == 1) {
                    printf("\nDigite a mensagem: ");
                    if (!fgets(textoProcessado, sizeof(textoProcessado), stdin)) {
                        fprintf(stderr, "Erro ao ler a mensagem digitada. Tente novamente.\n");
                        continue;
                    }
                    textoProcessado[strcspn(textoProcessado, "\n")] = '\0'; // Remove a quebra de linha
                } else if (metodoEntrada == 2) {
                    if (!lerEPrepararTextoDoArquivo(textoProcessado, sizeof(textoProcessado))) {
                        continue; // Erro já foi reportado pela função
                    }
                } else {
                    printf("Opção de entrada inválida!\n");
                    continue;
                }

                if (tipoCifra == 1) { // César
                    printf("\nDigite a chave numérica: ");
                    int chaveNumerica;
                    if (scanf("%d", &chaveNumerica) != 1) {
                        while (getchar() != '\n');
                        printf("Chave inválida! Por favor, digite um número.\n");
                        continue;
                    }
                    while (getchar() != '\n');

                    aplicarCifraCesar(textoProcessado, chaveNumerica, modoCriptografia);
                } else if (tipoCifra == 2) { // Vigenère
                    printf("\nDigite a chave (apenas letras): ");
                    if (!fgets(chaveCriptografica, sizeof(chaveCriptografica), stdin)) {
                        fprintf(stderr, "Erro ao ler a chave digitada. Tente novamente.\n");
                        continue;
                    }
                    chaveCriptografica[strcspn(chaveCriptografica, "\n")] = '\0';

                    if (!contemApenasLetras(chaveCriptografica) || strlen(chaveCriptografica) == 0) {
                        printf("Erro: A chave deve conter apenas letras e não pode ser vazia!\n");
                        continue;
                    }

                    aplicarCifraVigenere(textoProcessado, chaveCriptografica, modoCriptografia);
                } else {
                    printf("Tipo de cifra inválido!\n");
                    continue;
                }

                printf("\nResultado: %s\n", textoProcessado);
                break;
            }

            case 3:
                printf("Encerrando programa...\n");
                break;

            default:
                printf("Opção inválida! Tente novamente.\n");
        }
    } while (opcaoMenu != 3);

    return 0;
}