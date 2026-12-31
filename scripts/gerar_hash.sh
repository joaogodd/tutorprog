#!/usr/bin/env bash
# Resumo digital (hash) do código-fonte para o pedido de registro no INPI (e-Software).
# O INPI recebe UM resumo por pedido, calculado sobre um único arquivo. Por isso o script
# empacota src/ em um .tar reprodutível (ordem, datas e donos fixos) e calcula o hash desse
# arquivo. Qualquer pessoa que rode o script na mesma versão obtém exatamente o mesmo resumo.
# Uso: bash scripts/gerar_hash.sh   (Linux ou WSL, GNU tar)
set -euo pipefail
cd "$(dirname "$0")/.."

VERSAO="${1:-v1.0.0}"
PACOTE="docs/inpi/codigo_fonte_tutorprog_${VERSAO}.tar"
RESUMO="docs/inpi/RESUMO_HASH.txt"

mkdir -p docs/inpi
tar --sort=name --mtime='2027-01-01 00:00:00Z' --owner=0 --group=0 --numeric-owner \
    --mode='a=r,u+w' --format=gnu -cf "$PACOTE" src/*.c src/*.h

{
  echo "TutorProg ${VERSAO} - resumo digital do código-fonte"
  echo "Arquivo de entrada: $(basename "$PACOTE") ($(wc -c < "$PACOTE") bytes)"
  echo "Conteúdo: $(tar -tf "$PACOTE" | tr '\n' ' ')"
  echo
  echo "SHA-256: $(sha256sum "$PACOTE" | cut -d' ' -f1)"
  echo "SHA-512: $(sha512sum "$PACOTE" | cut -d' ' -f1)"
  echo
  echo "Hash individual de cada arquivo (conferência):"
  sha256sum src/*.c src/*.h
} > "$RESUMO"

cat "$RESUMO"
