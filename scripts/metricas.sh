#!/usr/bin/env bash
# Extrai as três métricas do painel de qualidade do TutorProg:
#   1) complexidade ciclomática (lizard)
#   2) cobertura de testes (gcov, linhas e desvios)
#   3) densidade de defeitos (issues com rótulo "bug" por KLOC)
# Uso: bash scripts/metricas.sh <versao> <defeitos_registrados>
set -euo pipefail

VERSAO="${1:-dev}"
DEFEITOS="${2:-0}"
LIMITE_CCN=10
SAIDA="metricas/historico.csv"

mkdir -p build metricas
make check > build/check.log 2>&1 || { echo "make check falhou, veja build/check.log"; exit 1; }

# Cobertura: soma linhas e desvios de todos os arquivos de produção
read -r COB_LINHAS COB_DESVIOS < <(
  gcov -b -n build/main.gcno build/tutor.gcno 2>/dev/null | awk '
    /^File/ {arq=$2}
    /^Lines executed/ && arq!="" {split($0,a,/[:% ]+/); lt+=a[5]; lc+=a[3]*a[5]/100; arq=""}
    /^Taken at least once/ {split($0,b,/[:% ]+/); dt+=b[7]; dc+=b[5]*b[7]/100}
    END {printf "%.2f %.2f\n", (lt?100*lc/lt:0), (dt?100*dc/dt:0)}')

# Complexidade: média, máximo e funções acima do limite
read -r FUNCOES CCN_MEDIO CCN_MAX ACIMA < <(
  lizard --csv -C 99 src/ | awk -F, -v lim="$LIMITE_CCN" '
    {n++; ccn+=$2; if ($2>max) max=$2; if ($2>lim) acima++}
    END {printf "%d %.2f %d %d\n", n, (n?ccn/n:0), max, acima+0}')
# NLOC total (linhas de código sem comentários e linhas em branco)
NLOC=$(lizard -C 99 src/ | awk '/^Total nloc/ {getline; getline; print $1}')

DENSIDADE=$(awk -v d="$DEFEITOS" -v n="$NLOC" 'BEGIN {printf "%.1f", (n? d/(n/1000):0)}')

[ -f "$SAIDA" ] || echo "versao,nloc,funcoes,ccn_medio,ccn_max,funcoes_acima_${LIMITE_CCN},cobertura_linhas,cobertura_desvios,alertas_estaticos,defeitos,defeitos_por_kloc" > "$SAIDA"
echo "$VERSAO,$NLOC,$FUNCOES,$CCN_MEDIO,$CCN_MAX,$ACIMA,$COB_LINHAS,$COB_DESVIOS,0,$DEFEITOS,$DENSIDADE" >> "$SAIDA"

echo "Versão $VERSAO | NLOC $NLOC | CCN médio $CCN_MEDIO, máx $CCN_MAX ($ACIMA acima de $LIMITE_CCN)"
echo "Cobertura: linhas $COB_LINHAS% | desvios $COB_DESVIOS% | Defeitos $DEFEITOS ($DENSIDADE/KLOC)"
