# Benchmark de extração e sincronização no Linux

Demonstração derivada de uma metodologia de pesquisa sobre desempenho de armazenamento em máquinas virtuais OpenStack. O script gera um TAR.GZ com dados sintéticos a partir de uma semente, extrai a carga e mede quanto tempo é gasto na extração e na sincronização das escritas.

## Executar

No terminal Linux, entre nesta pasta. Use Python 3.12 ou posterior e o utilitário `sync` do GNU Coreutils. Informe um diretório gravável no sistema de arquivos que deseja medir. A carga padrão gera 1.200 arquivos de 4 KiB cada. A entrada e os arquivos extraídos ficam em diretórios temporários e são removidos ao final.

```sh
python3 benchmark.py --destino .
```

A saída JSON informa a semente, as dimensões da carga, o SHA-256 do arquivo compactado, as versões de Python e zlib, a quantidade e o volume extraídos e os tempos em segundos. O SHA-256 permite conferir se rodadas usaram exatamente o mesmo arquivo de entrada.

## Comparar rodadas

- Use a mesma semente, os mesmos parâmetros e a mesma versão de Python e zlib. Confirme o SHA-256 antes de comparar.
- Para estudar o volume de saída, coloque a entrada em outro sistema de arquivos com `--entrada`. Registre onde a entrada ficou, o sistema de arquivos de destino, as condições de cache e a carga concorrente.
- Repita a medição e compare a mediana e a dispersão. A extração inclui descompressão e criação de arquivos. `sync -f` sincroniza todo o sistema de arquivos de destino, então escritas de outros processos podem afetar a segunda etapa.
- Esta demonstração mede tempo de aplicação. Em um ensaio de QoS, combine a medição com os contadores do dispositivo e compare rodadas com e sem limite, em isolamento e sob concorrência.
