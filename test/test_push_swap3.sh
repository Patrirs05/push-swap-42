#!/usr/bin/env bash
[ -z "$BASH_VERSION" ] && { echo "Ejecuta este script con bash: bash test_push_swap.sh"; exit 1; }
# ============================================================================
#  test_push_swap.sh  -  Tests de la hoja de correccion de push_swap (42)
#
#  Uso:   ./test_push_swap.sh                  todo
#         ./test_push_swap.sh errors identity  solo esas secciones
#         RUNS=50 ./test_push_swap.sh middle advanced
#         VERBOSE=1 ./test_push_swap.sh        detalla tambien los casos OK
#
#  Secciones de la HOJA : leaks errors identity simple five middle advanced
#  Secciones EXTRA      : flags bench format disorder makefile
#  (alias: perf = middle + advanced)
#
#  Variables: PS=./push_swap  CHECKER=./checker_linux (autodetecta)
#             RUNS=20  TIMEOUT=10  VERBOSE=0  NO_COLOR=1
# ============================================================================

PS="${PS:-./push_swap}"
RUNS="${RUNS:-20}"
TIMEOUT="${TIMEOUT:-10}"
VERBOSE="${VERBOSE:-0}"
FAILDIR="./push_swap_failures"

if [ -z "$CHECKER" ]; then
	for c in ./checker_linux ./checker_Mac ./checker_OS ./checker; do
		[ -x "$c" ] && CHECKER="$c" && break
	done
fi

# --- Colores (se desactivan si no es terminal o NO_COLOR) -------------------
if [ -t 1 ] && [ -z "$NO_COLOR" ]; then
	G=$'\033[32m'; R=$'\033[31m'; Y=$'\033[33m'; B=$'\033[34m'; D=$'\033[2m'; W=$'\033[1m'; N=$'\033[0m'
else G=""; R=""; Y=""; B=""; D=""; W=""; N=""; fi

TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
TO=""; command -v timeout >/dev/null && TO="timeout $TIMEOUT"
NFAILFILES=0
TOTAL_PASS=0; TOTAL_FAIL=0; TOTAL_WARN=0
SB=()           # marcador final: "tipo|nombre|resultado|ok(1/0/-)"
PERF_PTS=0

[ -x "$PS" ] || { echo "${R}No existe $PS. Compila con make y ejecuta desde la raiz del repo.${N}"; exit 1; }
[ -n "$CHECKER" ] && [ -x "$CHECKER" ] || { echo "${R}No encuentro el checker. Usa: CHECKER=./checker_OS $0${N}"; exit 1; }

# ============================================================================
#  CAPA DE SALIDA
# ============================================================================
SEC_FAIL=0; SEC_WARN=0; SEC_NAME=""; SEC_KIND=""
G_TITLE=""; G_N=0; G_BAD=0; G_MSG=(); G_NOTE=""

section() { # section KIND "titulo" "que comprueba"
	SEC_KIND="$1"; SEC_NAME="$2"; SEC_FAIL=0; SEC_WARN=0
	local tag="HOJA"; [ "$1" = extra ] && tag="EXTRA"
	printf "\n${W}${B}+-- [%s] %s${N}\n" "$tag" "$2"
	[ -n "$3" ] && printf "${D}|  %s${N}\n" "$3"
}
section_end() { # section_end [resultado_personalizado] [ok=1/0]
	local verdict ok
	if [ -n "$1" ]; then verdict="$1"; ok="$2"
	elif [ "$SEC_FAIL" -eq 0 ]; then verdict="YES"; ok=1
	else verdict="NO"; ok=0; fi
	[ "$SEC_KIND" = extra ] && [ "$ok" = 1 ] && [ "$SEC_WARN" -gt 0 ] && verdict="OK con avisos"
	if [ "$ok" = 1 ]; then printf "${W}${G}+-- RESULTADO: %s  [ OK ]${N}\n" "$verdict"
	else printf "${W}${R}+-- RESULTADO: %s  [FAIL]${N}\n" "$verdict"; fi
	SB+=("$SEC_KIND|$SEC_NAME|$verdict|$ok")
}
gstart() { G_TITLE="$1"; G_N=0; G_BAD=0; G_MSG=(); G_NOTE=""; }
gpass()  { G_N=$((G_N+1)); }
gfail()  { G_N=$((G_N+1)); G_BAD=$((G_BAD+1)); if [ -n "$2" ]; then G_MSG+=("$1"$'\n'"$2"); else G_MSG+=("$1"); fi; }   # $1 = que fallo, $2 = comando para reproducir
gnote()  { G_NOTE="$1"; }
gend() {
	local okn=$((G_N-G_BAD)) cnt=""
	[ "$G_N" -gt 1 ] && cnt=" ${D}($okn/$G_N)${N}"
	local note=""; [ -n "$G_NOTE" ] && note="  ${D}- $G_NOTE${N}"
	if [ "$G_BAD" -eq 0 ]; then
		TOTAL_PASS=$((TOTAL_PASS+1)); printf "| ${G}[ OK ]${N} %s%s%s\n" "$G_TITLE" "$cnt" "$note"
	else
		TOTAL_FAIL=$((TOTAL_FAIL+1)); SEC_FAIL=$((SEC_FAIL+1))
		printf "| ${R}[FAIL] %s${N}%s%s\n" "$G_TITLE" "$cnt" "$note"
		local i=0 m
		for m in "${G_MSG[@]}"; do
			i=$((i+1)); [ $i -gt 4 ] && { printf "|     ${D}... y %d fallos mas${N}\n" $((G_BAD-4)); break; }
			printf "|     ${R}->${N} %s\n" "$(echo "$m" | head -1)"
			echo "$m" | sed -n '2,$p' | sed "s/^/|       ${D}reproducir:${N} /"
		done
	fi
}
line_ok()   { TOTAL_PASS=$((TOTAL_PASS+1)); printf "| ${G}[ OK ]${N} %s\n" "$1"; }
line_ko()   { TOTAL_FAIL=$((TOTAL_FAIL+1)); SEC_FAIL=$((SEC_FAIL+1)); printf "| ${R}[FAIL] %s${N}\n" "$1"; [ -n "$2" ] && printf "|       ${D}reproducir:${N} %s\n" "$2"; }
line_warn() { TOTAL_WARN=$((TOTAL_WARN+1)); SEC_WARN=$((SEC_WARN+1)); printf "| ${Y}[WARN] %s${N}\n" "$1"; }
line_info() { printf "| ${D}[INFO] %s${N}\n" "$1"; }

# ============================================================================
#  UTILIDADES
# ============================================================================
gen() { # gen N MIN MAX  -> N enteros distintos aleatorios
	awk -v n="$1" -v lo="$2" -v hi="$3" -v seed="$RANDOM$RANDOM" 'BEGIN{
		srand(seed); r=hi-lo+1;
		for(i=0;i<r;i++) a[i]=lo+i;
		for(i=r-1;i>0;i--){j=int(rand()*(i+1)); t=a[i];a[i]=a[j];a[j]=t}
		for(i=0;i<n;i++) printf "%s%d",(i?" ":""),a[i]; print "" }'
}
gen_sorted()  { seq -s' ' 0 $(($1-1)); }
gen_reverse() { seq -s' ' $(($1-1)) -1 0; }
gen_near() {  # N K -> ordenado con K swaps de vecinos
	awk -v n="$1" -v k="$2" -v seed="$RANDOM$RANDOM" 'BEGIN{
		srand(seed); for(i=0;i<n;i++)a[i]=i;
		for(s=0;s<k;s++){i=int(rand()*(n-1)); t=a[i];a[i]=a[i+1];a[i+1]=t}
		for(i=0;i<n;i++) printf "%s%d",(i?" ":""),a[i]; print "" }'
}
disorder() { echo "$1" | awk '{m=0;t=0;for(i=1;i<=NF;i++)for(j=i+1;j<=NF;j++){t++; if($i+0>$j+0)m++}
		printf "%.6f", (t? m/t : 0)}'; }

# repro FLAGS ARGS -> comando para reproducir (guarda args largos en fichero)
repro() {
	local flags="$1" args="$2" f
	if [ ${#args} -le 70 ]; then
		echo "ARG=\"$args\"; $PS $flags \$ARG | $CHECKER \$ARG"
	else
		mkdir -p "$FAILDIR"; NFAILFILES=$((NFAILFILES+1)); f="$FAILDIR/fail_$NFAILFILES.txt"
		echo "$args" >"$f"
		echo "ARG=\"\$(cat $f)\"; $PS $flags \$ARG | $CHECKER \$ARG"
	fi
}
run_ps() { # run_ps FLAGS ARGS
	# shellcheck disable=SC2086
	$TO $PS $1 $2 >"$TMP/out" 2>"$TMP/err"; RC=$?
	OPS=$(wc -l <"$TMP/out" | tr -d ' ')
}
check_sort() { # check_sort FLAGS ARGS -> RES, OPS
	run_ps "$1" "$2"
	# shellcheck disable=SC2086
	RES=$($CHECKER $2 <"$TMP/out" 2>&1)
	[ $RC -eq 124 ] && RES="TIMEOUT(>${TIMEOUT}s)"
	[ $RC -ge 126 ] && RES="CRASH(rc=$RC)"
}
points() { local o=$1; shift; local p=5 t; for t in "$@"; do [ "$o" -lt "$t" ] && { echo $p; return; }; p=$((p-1)); done; echo 0; }
bar() { local p=$1 s="" i; for i in 1 2 3 4 5; do [ $i -le "$p" ] && s="${s}#" || s="${s}-"; done; echo "$s"; }
# sorted_ok FLAGS ARGS MAXOPS  -> gpass/gfail en el grupo actual
sorted_ok() {
	check_sort "$1" "$2"
	if [ "$RES" != "OK" ]; then gfail "checker dijo '$RES' con ${#2}-chars de entrada [$(echo "$2" | cut -c1-40)...]" "$(repro "$1" "$2")"
	elif [ -n "$3" ] && [ "$OPS" -gt "$3" ]; then gfail "OK pero $OPS instrucciones (max $3)  entrada: $(echo "$2" | cut -c1-50)" "$(repro "$1" "$2")"
	else gpass; fi
}

# ============================================================================
#  1. MEMORY LEAKS
# ============================================================================
t_leaks() {
	section sheet "1. Memory leaks" "Con 1 leak la nota final es 0. Se usa valgrind (o 'leaks' en Mac)."
	local VG=""
	if command -v valgrind >/dev/null; then
		VG="valgrind --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --error-exitcode=42 -q"
	elif command -v leaks >/dev/null; then VG="leaks --atExit --"
	else line_warn "no hay valgrind ni leaks instalados -> NO se pudo comprobar (sudo apt install valgrind)"; SEC_KIND=extra; section_end "NO COMPROBADO" 0; return; fi

	line_info "valgrind es lento: cada grupo puede tardar unos segundos, espera..."
	run_vg() { # run_vg "etiqueta" args...
		local lbl="$1"; shift
		$VG $PS "$@" >/dev/null 2>"$TMP/vg"; local rc=$?
		if [ $rc -eq 42 ] || grep -qE "definitely lost: [1-9]|indirectly lost: [1-9]|still reachable: [1-9]|Invalid (read|write)|Conditional jump|leaks for [1-9]" "$TMP/vg"; then
			gfail "$lbl" "$VG $PS $* >/dev/null"; return
		fi
		gpass
	}
	gstart "Ejecuciones normales (3, 5, 10, 100, 500 numeros)"
	run_vg "3 numeros"   3 2 1
	run_vg "5 numeros"   5 4 3 2 1
	run_vg "10 numeros"  $(gen 10 -50 50)
	run_vg "100 numeros" $(gen 100 -500 500)
	run_vg "500 numeros" $(gen 500 -5000 5000)
	run_vg "ya ordenado" 1 2 3 4 5
	run_vg "un solo numero" 42
	gend
	gstart "Cada estrategia por separado (100 numeros)"
	for f in --simple --medium --complex --adaptive; do run_vg "$f" $f $(gen 100 -500 500); done
	gend
	gstart "Rutas de error (no deben dejar memoria sin liberar)"
	run_vg "sin argumentos"; run_vg "no numerico" abc; run_vg "duplicado" 1 2 1
	run_vg "overflow" 1 2147483648; run_vg "mezcla" 1 2 a 3; run_vg "vacio" ""
	run_vg "flag + error" --simple 3 2 3
	gend
	gstart "Modo --bench"
	run_vg "--bench" --bench $(gen 50 0 99); run_vg "--bench --complex" --bench --complex $(gen 50 0 99)
	gend
	line_info "En la defensa mira tambien 'top' con 500 numeros: la memoria no debe crecer de forma rara."
	section_end
}

# ============================================================================
#  2. ERROR MANAGEMENT
# ============================================================================
t_errors() {
	section sheet "2. Error management" "Debe salir 'Error\\n' por stderr (nada por stdout). Sin parametros: no muestra nada."
	err_case() { # err_case args...   (usa el grupo actual)
		$TO $PS "$@" >"$TMP/out" 2>"$TMP/err"; local rc=$?
		if [ ! -s "$TMP/out" ] && [ "$(cat "$TMP/err")" = "Error" ] && [ $rc -lt 124 ]; then gpass
		else gfail "'$*' -> stdout='$(head -c30 "$TMP/out" | tr '\n' ' ')' stderr='$(head -c30 "$TMP/err" | tr '\n' ' ')' rc=$rc" "$PS $*"; fi
	}
	gstart "Test 1: parametros NO numericos -> Error"
	err_case abc; err_case 0 one 2 3; err_case 12a 3; err_case -; err_case +; err_case 3 --5
	err_case +-5 1; err_case 1.5 2; err_case "" ; err_case 1 "" 2; err_case "1 a" ; err_case 0x10 1
	gend
	gstart "Test 2: parametros DUPLICADOS -> Error"
	err_case 3 2 3; err_case 1 1; err_case +1 1; err_case 0 -0; err_case 5 4 3 2 1 0 -1 5; err_case 007 7
	gend
	gstart "Test 3: numero mayor que MAXINT (o menor que MININT) -> Error"
	err_case 2147483648; err_case 1 2 2147483648; err_case -2147483649 1
	err_case 99999999999999999999; err_case -99999999999999999999 1
	err_case 9223372036854775808; err_case 000000000000000002147483648
	gend
	gstart "Test 4: SIN parametros -> no muestra nada y devuelve el prompt"
	$TO $PS >"$TMP/out" 2>"$TMP/err"; local rc=$?
	if [ ! -s "$TMP/out" ] && [ ! -s "$TMP/err" ] && [ $rc -lt 124 ]; then gpass
	else gfail "stdout='$(head -c30 "$TMP/out" | tr '\n' ' ')' stderr='$(head -c30 "$TMP/err" | tr '\n' ' ')' rc=$rc" "$PS"; fi
	gend

	gstart "EXTRA: errores tambien con flags (--simple/--medium/--complex/--adaptive/--bench)"
	err_case --adaptive 0 one 2 3; err_case --simple 3 2 3; err_case --medium 1 2147483648
	err_case --complex 1 2 1; err_case --bench a b; err_case --foo 3 2 1
	gend
	gstart "EXTRA: limites VALIDOS no deben dar error (INT_MAX, INT_MIN, +5, 007, -0)"
	for a in "2147483647 -2147483648" "-2147483648 0 2147483647" "+5 3 -2" "007 3 1" "-0" "0"; do
		check_sort "" "$a"
		if [ "$RES" = "OK" ] && [ ! -s "$TMP/err" ]; then gpass; else gfail "'$a' -> $RES $(head -c30 "$TMP/err")" "$(repro "" "$a")"; fi
	done
	gend
	$TO $PS "3 2 1" >"$TMP/out" 2>"$TMP/err"
	if [ "$($CHECKER 3 2 1 <"$TMP/out" 2>&1)" = "OK" ]; then line_ok "EXTRA: un solo argumento entre comillas \"3 2 1\" tambien funciona"
	else line_info "\"3 2 1\" como UN argumento no se parsea (opcional; el subject habla de lista de argumentos)"; fi
	section_end
}

# ============================================================================
#  3. IDENTITY
# ============================================================================
t_identity() {
	section sheet "3. Identity test" "Lista ya ordenada -> 0 instrucciones (no debe imprimir nada)."
	ident() { # ident "arg"  (comprueba sin flag + con todos los flags)
		local f
		for f in "" --simple --medium --complex --adaptive; do
			run_ps "$f" "$1"
			if [ "$OPS" -eq 0 ] && [ $RC -eq 0 ] && [ ! -s "$TMP/err" ]; then gpass; else gfail "'${f:-sin flag}' dio $OPS instrucciones (rc=$RC)" "$PS $f $1"; fi
		done
	}
	gstart "Test 1: ./push_swap 42";                     ident "42";                    gend
	gstart "Test 2: ./push_swap 2 3";                    ident "2 3";                   gend
	gstart "Test 3: ./push_swap 0 1 2 3";                ident "0 1 2 3";               gend
	gstart "Test 4: ./push_swap 0 1 2 3 4 5 6 7 8 9";    ident "0 1 2 3 4 5 6 7 8 9";   gend
	gstart "Test 5: entre 0 y 9 valores ordenados al azar (x10)"
	local k n a
	for k in $(seq 10); do n=$((RANDOM % 10 + 1)); a=$(gen $n -100 100 | tr ' ' '\n' | sort -n | tr '\n' ' ')
		run_ps "" "$a"; [ "$OPS" -eq 0 ] && gpass || gfail "'$a' dio $OPS instrucciones" "$PS $a"; done
	gend
	gstart "EXTRA: ordenados grandes y con negativos / limites"
	for a in "$(gen_sorted 100)" "$(gen_sorted 500)" "-5 -1 0 3" "-2147483648 0 2147483647"; do
		run_ps "" "$a"; [ "$OPS" -eq 0 ] && gpass || gfail "dio $OPS instrucciones con '$(echo "$a" | cut -c1-40)'" "$(repro "" "$a")"; done
	gend
	section_end
}

# ============================================================================
#  4. SIMPLE VERSION
# ============================================================================
t_simple() {
	section sheet "4. Push_swap - Simple version" "3 elementos: OK y como maximo 3 instrucciones."
	gstart "Test 1: ARG=\"2 1 0\" -> OK y 2 o 3 instrucciones"
	check_sort "" "2 1 0"
	if [ "$RES" = "OK" ] && { [ "$OPS" -eq 2 ] || [ "$OPS" -eq 3 ]; }; then gpass; gnote "$OPS instrucciones"
	else gfail "dio $RES con $OPS instrucciones (esperado OK y 2 o 3)" "$(repro "" "2 1 0")"; fi
	gend
	gstart "Test 2: todas las permutaciones de 3 valores (anti-trampa) -> OK y 0..3 instrucciones"
	local p mx=0
	for p in "0 1 2" "0 2 1" "1 0 2" "1 2 0" "2 0 1" "2 1 0" "5 -3 9" "-1 -2 -3" "100 0 50" "7 8 6" "$(gen 3 -99 99)" "$(gen 3 -99 99)"; do
		sorted_ok "" "$p" 3; [ "$OPS" -gt "$mx" ] && mx=$OPS; done
	gnote "maximo visto: $mx instrucciones"; gend
	gstart "EXTRA: 2 elementos -> OK y max 1 instruccion"
	for p in "2 1" "1 2" "-1 -2" "5 -5"; do sorted_ok "" "$p" 1; done; gend
	gstart "EXTRA: 3 elementos con cada flag (--simple/--medium/--complex/--adaptive)"
	for f in --simple --medium --complex --adaptive; do for p in "2 1 0" "1 0 2" "2 0 1" "1 2 0" "0 2 1"; do sorted_ok "$f" "$p"; done; done; gend
	section_end
}

# ============================================================================
#  5. ANOTHER SIMPLE VERSION
# ============================================================================
t_five() {
	section sheet "5. Another simple version" "5 elementos: OK y como maximo 12 instrucciones."
	gstart "Test 1: ARG=\"1 5 2 4 3\" -> OK y <= 12 instrucciones"
	check_sort "" "1 5 2 4 3"
	if [ "$RES" = "OK" ] && [ "$OPS" -le 12 ]; then gpass; gnote "$OPS instrucciones$([ "$OPS" -le 8 ] && echo ' - KUDOS! (<= 8)')"
	else gfail "dio $RES con $OPS instrucciones (max 12)" "$(repro "" "1 5 2 4 3")"; fi
	gend
	gstart "Test 2: TODAS las 120 permutaciones de 5 valores (incl. negativos) -> OK y <= 12"
	local vals=(-50 -2 0 7 1000) i j k l m cnt=0 mx=0 sum=0 a
	for i in 0 1 2 3 4; do for j in 0 1 2 3 4; do [ $j = $i ] && continue
	for k in 0 1 2 3 4; do { [ $k = $i ] || [ $k = $j ]; } && continue
	for l in 0 1 2 3 4; do { [ $l = $i ] || [ $l = $j ] || [ $l = $k ]; } && continue
		m=$((10-i-j-k-l)); a="${vals[i]} ${vals[j]} ${vals[k]} ${vals[l]} ${vals[m]}"
		sorted_ok "" "$a" 12; cnt=$((cnt+1)); sum=$((sum+OPS)); [ "$OPS" -gt "$mx" ] && mx=$OPS
	done; done; done; done
	gnote "media $((sum/cnt)) - maximo $mx"
	gend
	gstart "EXTRA: 4 elementos (24 permutaciones) -> OK"
	for i in 0 1 2 3; do for j in 0 1 2 3; do [ $j = $i ] && continue
	for k in 0 1 2 3; do { [ $k = $i ] || [ $k = $j ]; } && continue
		l=$((6-i-j-k)); sorted_ok "" "$i $j $k $l"
	done; done; done
	gend
	gstart "EXTRA: 5 aleatorios (x30) con cada flag"
	for f in --simple --medium --complex --adaptive; do for r in $(seq 30); do sorted_ok "$f" "$(gen 5 -20 20)"; done; done
	gend
	section_end
}

# ============================================================================
#  6 y 7. RENDIMIENTO
# ============================================================================
perf_run() { # perf_run N FLAGS RUNS -> WORST BEST AVG BADN ; guarda 1er fallo
	local n=$1 f="$2" runs=$3 max=0 min=999999999 sum=0 bad=0 a
	BADARG=""; BADRES=""
	for r in $(seq "$runs"); do
		a=$(gen "$n" -$((n*10)) $((n*10))); check_sort "$f" "$a"
		if [ "$RES" != "OK" ]; then bad=$((bad+1)); [ -z "$BADARG" ] && { BADARG="$a"; BADRES="$RES"; }; fi
		[ "$OPS" -gt "$max" ] && max=$OPS; [ "$OPS" -lt "$min" ] && min=$OPS; sum=$((sum+OPS))
	done
	WORST=$max; BEST=$min; AVG=$((sum/runs)); BADN=$bad
}
perf_section() { # perf_section N "titulo" min t5 t4 t3 t2 t1 -- sheet_title
	local n=$1 title="$2" cut=$3 good=$4 exc=$5; shift 5
	section sheet "$title" "$n numeros aleatorios x $RUNS ejecuciones. Nota segun el PEOR caso (como haria un corrector estricto)."
	line_info "ejecutando $RUNS pruebas de $n numeros, espera..."
	perf_run "$n" "" "$RUNS"
	gstart "El checker da OK en las $RUNS ejecuciones"
	if [ "$BADN" -eq 0 ]; then for r in $(seq "$RUNS"); do gpass; done
	else for r in $(seq "$BADN"); do gfail "checker dio '$BADRES' en $BADN/$RUNS ejecuciones" "$(repro "" "$BADARG")"; done; fi
	gend
	local pts; pts=$(points "$WORST" "$@"); [ "$BADN" -ne 0 ] && pts=0
	printf "|   ${D}instrucciones:${N} minimo ${W}%s${N} - media ${W}%s${N} - peor ${W}%s${N}\n" "$BEST" "$AVG" "$WORST"
	local t5=$1 t4=$2 t3=$3 t2=$4 t1=$5 s="" mark
	for pair in "5:$t5" "4:$t4" "3:$t3" "2:$t2" "1:$t1"; do
		mark=""; [ "$pts" = "${pair%%:*}" ] && mark=" ${G}<-- AQUI${N}"
		printf "|   ${D}%s pts: < %-6s${N}%s\n" "${pair%%:*}" "${pair#*:}" "$mark"
	done
	[ "$pts" = 0 ] && printf "|   ${R}0 pts: >= %s${N} ${R}<-- AQUI${N}\n" "$t1"
	printf "|   ${D}subject:${N} <%s aprueba - <%s bueno - <%s excelente\n" "$cut" "$good" "$exc"
	[ "$WORST" -ge "$cut" ] && line_ko "El peor caso ($WORST) NO supera el corte minimo del subject (<$cut)"
	PERF_PTS=$((PERF_PTS+pts))
	section_end "$pts/5  $(bar "$pts")" "$([ "$pts" -ge 1 ] && echo 1 || echo 0)"
}
t_middle() { perf_section 100 "6. Push_swap - Middle version (100 numeros)" 2000 1500 700 700 900 1100 1300 1500; }
t_advanced() { perf_section 500 "7. Push_swap - Advanced version (500 numeros)" 12000 8000 5500 5500 7000 8500 10000 11500; }

# ============================================================================
#  EXTRA: flags
# ============================================================================
t_flags() {
	section extra "Selector de estrategia" "--simple --medium --complex --adaptive (por defecto: adaptive) con cualquier tamanyo."
	local f n a r
	for f in "" --simple --medium --complex --adaptive; do
		gstart "${f:-sin flag (adaptive por defecto)}: ordena 1,2,3,4,5,6,10,30,100,500 numeros"
		for n in 1 2 3 4 5 6 10 30 100 500; do for r in 1 2 3; do sorted_ok "$f" "$(gen "$n" -$((n*5)) $((n*5)))"; done; done
		gend
	done
	check_sort "--complex" "5 4 3 2 1"; [ "$RES" = "OK" ] && line_ok "flag colocada antes de los numeros funciona" || line_ko "flag antes de los numeros -> $RES"
	declare -A res
	for n in 100 500; do
		a=$(gen $n -$((n*10)) $((n*10)))
		for f in --simple --medium --complex --adaptive; do check_sort "$f" "$a"; res[$f]=$OPS; done
		line_info "$n aleatorios -> simple=${res[--simple]}  medium=${res[--medium]}  complex=${res[--complex]}  adaptive=${res[--adaptive]}"
	done
	if [ "${res[--simple]}" -gt "${res[--medium]}" ] && [ "${res[--medium]}" -ge "${res[--complex]}" ]; then
		line_ok "con 500: simple > medium >= complex (coherente con O(n^2) > O(nsqrtn) > O(n log n))"
	else line_warn "con 500 NO se cumple simple > medium >= complex: cada flag usa de verdad SU algoritmo?"; fi
	section_end
}

# ============================================================================
#  EXTRA: bench
# ============================================================================
t_bench() {
	section extra "Modo --bench" "Metricas por stderr; stdout intacto; solo aparece con la flag."
	local a="4 67 3 87 23 12 9 1" f exp
	gstart "stdout sigue siendo valido y ordena con --bench (con cada estrategia / orden de flags)"
	for f in "--bench" "--bench --simple" "--bench --medium" "--bench --complex" "--bench --adaptive" "--simple --bench" "--adaptive --bench"; do sorted_ok "$f" "$a"; done
	gend
	gstart "stderr con metricas SOLO si se pasa --bench"
	run_ps "" "$(gen 20 0 100)"; [ ! -s "$TMP/err" ] && gpass || gfail "sin --bench hay stderr: $(head -c50 "$TMP/err")" "$PS $(gen 20 0 100)"
	run_ps "--bench" "$a";       [ -s "$TMP/err" ]  && gpass || gfail "con --bench no hay nada en stderr" "$PS --bench $a"
	gend
	a=$(gen 50 0 999); exp=$(awk -v d="$(disorder "$a")" 'BEGIN{printf "%.2f", d*100}')
	run_ps "--bench" "$a"
	gstart "Indice de desorden en % con dos decimales (esperado: ${exp}%)"
	grep -qE '[0-9]+\.[0-9]{2} ?%' "$TMP/err" && gpass || gfail "no veo un 'NN.NN%' en la salida bench" "$PS --bench $a"
	grep -qE "(^|[^0-9.])${exp} ?%" "$TMP/err" && gpass || gfail "esperaba ${exp}% y bench dice: $(grep -m1 -iE 'disorder|desorden' "$TMP/err")" "$PS --bench $a"
	gend
	gstart "Nombre de estrategia y complejidad teorica (O(...))"
	for f in --simple --medium --complex --adaptive; do
		run_ps "--bench $f" "$(gen 30 0 99)"
		if grep -qiE "${f#--}" "$TMP/err" && grep -qE "O\(" "$TMP/err"; then gpass; else gfail "con $f falta nombre de estrategia o 'O(...)'" "$PS --bench $f 3 2 1 5 4"; fi
	done; gend
	gstart "Contadores de las 11 operaciones + total coherente con stdout"
	run_ps "--bench" "$(gen 30 0 99)"
	local missing=""; for op in sa sb ss pa pb ra rb rr rra rrb rrr; do grep -qw "$op" "$TMP/err" || missing="$missing $op"; done
	[ -z "$missing" ] && gpass || gfail "faltan contadores:$missing" "$PS --bench 5 4 3 2 1"
	grep -qE "(^|[^0-9])${OPS}([^0-9]|$)" "$TMP/err" && gpass || gfail "el total de ops en bench no coincide con las lineas de stdout ($OPS)" "$PS --bench 5 4 3 2 1"
	gend
	line_info "Salida de ejemplo de tu --bench (30 numeros):"
	run_ps "--bench" "$(gen 30 0 99)"; sed "s/^/|      ${D}/;s/$/${N}/" "$TMP/err"
	section_end
}

# ============================================================================
#  EXTRA: formato
# ============================================================================
t_format() {
	section extra "Formato de salida y robustez" "Solo operaciones validas separadas por \\n, Error exacto, sin crashes."
	local f a
	gstart "Solo lineas sa|sb|ss|pa|pb|ra|rb|rr|rra|rrb|rrr, acabadas en \\n (sin espacios ni lineas vacias)"
	for f in "" --simple --medium --complex --adaptive; do
		a=$(gen 60 -100 100); run_ps "$f" "$a"
		if grep -qvxE '(sa|sb|ss|pa|pb|ra|rb|rr|rra|rrb|rrr)' "$TMP/out"; then gfail "'${f:-default}' produce lineas invalidas" "$(repro "$f" "$a")"
		elif [ -n "$(tail -c1 "$TMP/out")" ]; then gfail "'${f:-default}' la salida no termina en \\n" "$(repro "$f" "$a")"
		else gpass; fi
	done; gend
	gstart "'Error\\n' exacto por stderr, nada por stdout"
	$TO $PS a >"$TMP/out" 2>"$TMP/err"
	[ ! -s "$TMP/out" ] && [ "$(od -An -c "$TMP/err" | tr -s ' ' | sed 's/^ //')" = "E r r o r \\n" ] && gpass || gfail "formato de Error incorrecto: $(od -An -c "$TMP/err" | head -1)" "$PS a"
	gend
	gstart "stderr vacio en ejecucion normal"
	$TO $PS 3 2 1 >"$TMP/out" 2>"$TMP/err"; [ ! -s "$TMP/err" ] && gpass || gfail "stderr no vacio" "$PS 3 2 1"
	gend
	gstart "Determinista: misma entrada -> mismas instrucciones"
	a=$(gen 100 0 999); run_ps "" "$a"; cp "$TMP/out" "$TMP/o1"; run_ps "" "$a"
	cmp -s "$TMP/o1" "$TMP/out" && gpass || gfail "dos ejecuciones iguales dan salidas distintas (rand?)" "$(repro "" "$a")"
	gend
	gstart "Ejemplo del subject: --complex 4 67 3 87 23 | checker -> OK"
	sorted_ok "--complex" "4 67 3 87 23"; gend
	gstart "Entradas raras: inversa/casi ordenada/negativas/valores grandes (100 y 500)"
	for n in 100 500; do
		sorted_ok "" "$(gen_reverse $n)"; sorted_ok "" "$(gen_near $n $((n/10)))"
		sorted_ok "" "$(gen $n -100000 -1)"; sorted_ok "" "$(gen $n 2147000000 2147483647)"
	done
	sorted_ok "" "2147483647 -2147483648 0 -1 1"
	gend
	gstart "5000 numeros con --complex sin crash ni timeout (${TIMEOUT}s)"
	a=$(gen 5000 -50000 50000); $TO $PS --complex $a >/dev/null 2>&1; local rc=$?
	[ $rc -lt 124 ] && gpass || gfail "rc=$rc (124=timeout, >=126=crash)" "$(repro "--complex" "$a")"
	gend
	section_end
}

# ============================================================================
#  EXTRA: adaptativo
# ============================================================================
t_disorder() {
	section extra "Estrategia adaptativa / indice de desorden" "<0.2 -> O(n) - 0.2..0.5 -> O(nsqrtn) - >=0.5 -> O(n log n)   (informativo)"
	local n spec a d bad=0
	for n in 100 500; do
		printf "|   ${W}n = %s${N}\n|   ${D}%-14s %-10s %-12s %s${N}\n" "$n" "entrada" "desorden" "ops adaptive" "resultado"
		for spec in sorted "near:$((n/50))" "near:$((n/10))" "near:$((n/2))" random reverse; do
			case $spec in
				sorted) a=$(gen_sorted $n);; near:*) a=$(gen_near $n ${spec#near:});;
				random) a=$(gen $n -$((n*10)) $((n*10)));; reverse) a=$(gen_reverse $n);;
			esac
			d=$(disorder "$a"); check_sort "--adaptive" "$a"
			if [ "$RES" = OK ]; then printf "|   %-14s %-10.4f %-12s ${G}OK${N}\n" "$spec" "$d" "$OPS"
			else printf "|   %-14s %-10.4f %-12s ${R}%s${N}\n" "$spec" "$d" "$OPS" "$RES"; bad=1; fi
		done
	done
	[ $bad -eq 0 ] && line_ok "adaptive ordena bien todos los niveles de desorden" || line_ko "adaptive fallo en algun nivel de desorden"
	a=$(gen_near 500 5); d=$(disorder "$a"); check_sort "--adaptive" "$a"
	if [ "$OPS" -le 6000 ]; then line_ok "desorden bajo ($d): $OPS ops (<= 12-n, comportamiento ~lineal)"
	else line_warn "desorden bajo ($d) pero $OPS ops: revisa que sea O(n)"; fi
	line_info "Prueba a mano listas con desorden ~0.19/0.20/0.49/0.50 y mira en --bench que la estrategia cambia."
	section_end
}

# ============================================================================
#  EXTRA: makefile
# ============================================================================
t_makefile() {
	section extra "Makefile / compilacion / norma (comprobacion rapida)" "Ejecuta el script desde la raiz del repo."
	[ -f Makefile ] || { line_warn "no hay Makefile en este directorio"; section_end; return; }
	local r miss=""
	for r in all clean fclean re; do grep -qE "^$r\s*:" Makefile || miss="$miss $r"; done
	grep -qE "^\\\$\(NAME\)\s*:" Makefile || miss="$miss \$(NAME)"
	[ -z "$miss" ] && line_ok "reglas NAME, all, clean, fclean, re presentes" || line_ko "faltan reglas:$miss"
	{ grep -q -- "-Wall" Makefile && grep -q -- "-Wextra" Makefile && grep -q -- "-Werror" Makefile; } \
		&& line_ok "flags -Wall -Wextra -Werror presentes" || line_ko "faltan flags -Wall -Wextra -Werror"
	grep -qE "^\s*CC\s*[:?]?=\s*cc\b" Makefile && line_ok "usa cc" || line_warn "no veo 'CC = cc'"
	make >/dev/null 2>&1; make 2>&1 >"$TMP/m2"
	if grep -qiE "cc |gcc|clang" "$TMP/m2" && ! grep -qiE "nothing to be done|up to date" "$TMP/m2"; then line_ko "make hace relink en la segunda llamada"
	else line_ok "sin relink en el segundo make"; fi
	if command -v norminette >/dev/null; then norminette 2>/dev/null | grep -q "Error" && line_ko "norminette encuentra errores (0 directo)" || line_ok "norminette sin errores"
	else line_info "norminette no instalada aqui: pasala en el campus"; fi
	grep -rnE "^\s*(static\s+)?(int|char|long|t_[a-z_]+)\s+\*?g_[a-z_]+" --include=*.c --include=*.h . 2>/dev/null | grep -v libft | grep -q . \
		&& line_ko "posible variable global (prohibidas)" || line_ok "no detecto variables globales"
	grep -rnwE "printf|strlen|strcmp|atoi|qsort|memcpy|calloc|realloc|fprintf|puts" --include=*.c . 2>/dev/null | grep -vE "ft_|libft" | grep -q . \
		&& line_warn "posibles funciones NO autorizadas (solo read, write, malloc, free, exit, ft_printf)" || line_ok "no detecto funciones prohibidas obvias"
	section_end
}

# ============================================================================
#  EJECUCION Y MARCADOR FINAL
# ============================================================================
SECTIONS="${*:-leaks errors identity simple five middle advanced flags bench format disorder makefile}"
SECTIONS="${SECTIONS//perf/middle advanced}"
printf "${W}push_swap tester${N}  ${D}PS=%s  CHECKER=%s  RUNS=%s${N}\n" "$PS" "$CHECKER" "$RUNS"
printf "${D}Leyenda: ${G}[ OK ]${D} correcto - ${R}[FAIL]${D} fallo (con comando para reproducir) - ${Y}[WARN]${D} aviso - [INFO] informacion${N}\n"
for s in $SECTIONS; do
	if declare -f "t_$s" >/dev/null; then "t_$s"; else echo "seccion desconocida: $s"; fi
done

printf "\n${W}+--------------------------------------------------------------+${N}\n"
printf "${W}|  MARCADOR FINAL (equivale a la hoja de correccion)           |${N}\n"
printf "${W}+--------------------------------------------------------------+${N}\n"
sheet_ok=1; extra_ko=0
for row in "${SB[@]}"; do
	IFS='|' read -r kind name verdict ok <<<"$row"
	[ "$kind" = extra ] && continue
	if [ "$ok" = 1 ]; then c=$G; i="[ OK ]"; else c=$R; i="[FAIL]"; sheet_ok=0; fi
	printf "  ${c}%s${N}  %-52s ${c}${W}%s${N}\n" "$i" "$name" "$verdict"
done
printf "  ${D}%s${N}\n" "--------------------------------------------------------------"
for row in "${SB[@]}"; do
	IFS='|' read -r kind name verdict ok <<<"$row"
	[ "$kind" = extra ] || continue
	if [ "$ok" = 1 ]; then c=$G; i="[ OK ]"; else c=$R; i="[FAIL]"; extra_ko=1; fi
	printf "  ${c}%s${N}  ${D}[extra]${N} %-44s ${c}%s${N}\n" "$i" "$name" "$verdict"
done
printf "\n  Puntos de rendimiento (100 + 500 numeros): ${W}%s/10${N}\n" "$PERF_PTS"
printf "  Comprobaciones: ${G}%d correctas${N} - ${R}%d con fallo${N} - ${Y}%d avisos${N}\n\n" "$TOTAL_PASS" "$TOTAL_FAIL" "$TOTAL_WARN"
if [ "$TOTAL_FAIL" -eq 0 ]; then printf "  ${W}${G}TODO CORRECTO: listo para la defensa.${N}\n"
else printf "  ${W}${R}HAY FALLOS: busca las lineas [FAIL] de arriba; cada una trae el comando para reproducirla.${N}\n"
	[ -d "$FAILDIR" ] && printf "  ${D}Las entradas largas que fallaron estan guardadas en %s/${N}\n" "$FAILDIR"; fi
exit $((TOTAL_FAIL > 0))
