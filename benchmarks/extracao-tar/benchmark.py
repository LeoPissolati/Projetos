"""Mede a extração e a sincronização de uma carga sintética no Linux."""

import argparse
import gzip
import hashlib
import io
import json
import random
import subprocess
import sys
import tarfile
import tempfile
import time
import zlib
from pathlib import Path


def gerar_arquivo(destino, diretorios, arquivos, bytes_por_arquivo, semente):
    rng = random.Random(semente)
    with destino.open("wb") as saida:
        with gzip.GzipFile(filename="", fileobj=saida, mode="wb", mtime=0,
                           compresslevel=1) as compactado:
            with tarfile.open(fileobj=compactado, mode="w|",
                              format=tarfile.USTAR_FORMAT) as tar:
                for diretorio in range(diretorios):
                    for indice in range(arquivos):
                        entrada = tarfile.TarInfo(f"d{diretorio:06d}/{indice:06d}.bin")
                        entrada.size = bytes_por_arquivo
                        entrada.mode = 0o600
                        tar.addfile(entrada, io.BytesIO(rng.randbytes(entrada.size)))


def medir(arquivo, destino):
    inicio = time.perf_counter()
    with tarfile.open(arquivo, "r:gz") as tar:
        tar.extractall(destino, filter="data")
    fim_extracao = time.perf_counter()
    subprocess.run(["sync", "-f", str(destino)], check=True)
    fim_sync = time.perf_counter()

    quantidade = 0
    bytes_extraidos = 0
    for entrada in destino.glob("*/*.bin"):
        quantidade += 1
        bytes_extraidos += entrada.stat().st_size

    return {
        "arquivos_extraidos": quantidade,
        "bytes_extraidos": bytes_extraidos,
        "extracao_s": fim_extracao - inicio,
        "sincronizacao_s": fim_sync - fim_extracao,
        "total_s": fim_sync - inicio,
    }


def positivo(valor):
    numero = int(valor)
    if numero < 1:
        raise argparse.ArgumentTypeError("informe um inteiro positivo")
    return numero


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--destino", type=Path, required=True,
                        help="diretório existente no sistema de arquivos a medir")
    parser.add_argument("--entrada", type=Path,
                        help="diretório para o TAR, por padrão o diretório temporário")
    parser.add_argument("--diretorios", type=positivo, default=12)
    parser.add_argument("--arquivos", type=positivo, default=100,
                        help="quantidade de arquivos por diretório")
    parser.add_argument("--bytes", type=positivo, default=4096)
    parser.add_argument("--semente", type=int, default=42)
    opts = parser.parse_args()

    with tempfile.TemporaryDirectory(prefix="tar-entrada-", dir=opts.entrada) as entrada:
        with tempfile.TemporaryDirectory(prefix="tar-saida-", dir=opts.destino) as saida:
            arquivo = Path(entrada) / "entrada.tar.gz"
            gerar_arquivo(arquivo, opts.diretorios, opts.arquivos, opts.bytes, opts.semente)
            with arquivo.open("rb") as dados:
                digest = hashlib.file_digest(dados, "sha256").hexdigest()
            resultado = medir(arquivo, Path(saida).resolve())
            quantidade = opts.diretorios * opts.arquivos
            if (resultado["arquivos_extraidos"], resultado["bytes_extraidos"]) != (
                quantidade, quantidade * opts.bytes
            ):
                raise RuntimeError("A carga extraída difere do volume esperado")

            print(json.dumps({
                "semente": opts.semente,
                "diretorios": opts.diretorios,
                "arquivos_por_diretorio": opts.arquivos,
                "bytes_por_arquivo": opts.bytes,
                "archive_bytes": arquivo.stat().st_size,
                "sha256": digest,
                "python": sys.version.split()[0],
                "zlib": zlib.ZLIB_RUNTIME_VERSION,
                **resultado,
            }, indent=2))


if __name__ == "__main__":
    main()
