#!/usr/bin/env bash

show_help() {
	echo "CPA --parse [dir]       parse problems from Competitive Companion (into dir, default: current folder)"
	echo "CPA --test   path/A.cpp  g++ -O2 build, run all samples"
	echo "CPA --debug  path/A.cpp  clang++ -DLOCAL build with sanitizers, run all samples"
	echo "CPA --stress path/A.cpp  stress test (gen.cpp and slow.cpp in the same folder)"
	echo "CPA --help               show this help"
}

parse_problem() {
	if [[ -n $1 ]]; then
		mkdir -p "$1" && cd "$1" || { echo -e "\033[1;31m󱙑  Can't use folder:\033[0m $1"; return 1; }
	fi

	echo -e "\033[1;33m󰮏\033[0m  Click the Parse Task in your browser"

	declare -a problems
	mapfile -t problems < <(python3 - <<'PY'
import json, threading
from http.server import BaseHTTPRequestHandler, HTTPServer

got = {}

def stop_later(sec):
	t = threading.Timer(sec, lambda: srv.shutdown())
	t.daemon = True
	t.start()

class H(BaseHTTPRequestHandler):
	def do_POST(self):
		try:
			d = json.loads(self.rfile.read(int(self.headers.get('Content-Length', 0))))
		except Exception:
			d = None
		self.send_response(200)
		self.send_header('Content-Length', '0')
		self.end_headers()
		if not d:
			return
		first = not got
		got[d['url']] = d
		if len(got) >= (d.get('batch') or {}).get('size', 1):
			threading.Thread(target=srv.shutdown).start()
		elif first:
			stop_later(5)   # don't hang if a request is lost
	def log_message(self, *a): pass

srv = HTTPServer(('127.0.0.1', 1327), H)
stop_later(120)             # give up if you never click
srv.serve_forever()
srv.server_close()
for d in got.values():
	print(json.dumps(d, separators=(',', ':')))
PY
)

	(( ${#problems[@]} )) || { echo "No data received"; return 1; }

	declare p url name n i
	declare -a names=()
	for p in "${problems[@]}"; do
		url=$(jq -r .url <<< "$p")
		name=${url%/}; name=${name##*/}

		mkdir -p "$name"
		touch "$name/$name.cpp"
		rm -f "$name"/*.in "$name"/*.out

		n=$(jq '.tests | length' <<< "$p")
		for ((i = 0; i < n; i++)); do
			jq -r ".tests[$i].input" <<< "$p" > "$name/$((i+1)).in"
			jq -r ".tests[$i].output" <<< "$p" > "$name/$((i+1)).out"
		done
		names+=("$name")
	done
	printf -v joined '%s, ' "${names[@]}"
	echo -e "\033[1;36m󱁯  Saved in $PWD:\033[0m ${joined%, }"
}


compile_file() {
	local src=$1 flag=$2

	echo -e "\033[1;34m  Compiling:\033[0m $src"

	if [[ "$flag" == --test ]]; then
		g++ -std=c++26 -include "$HOME/cp-library/Implementations/content/contest/debug.h" -O2 "$src" -o "${src%.*}" || return 1
	else
		clang++ -DLOCAL -include "$HOME/cp-library/Implementations/content/contest/debug.h" -std=c++26 -Wshadow -Wall -Wno-unused-result -g -fsanitize=address,undefined -D_GLIBCXX_DEBUG "$src" -o "${src%.*}" || return 1
	fi

	echo -e "\033[1;32m󰄲  Compilation successful:\033[0m $src"
}

run_test() {
	local src exe dir f pass=0 total=0
	src=$(realpath "$1")
	exe=${src%.*}
	dir=$(dirname "$src")
	# echo "debug: $dir $exe $src"

	for f in $(ls "$dir"/[0-9]*.in 2>/dev/null | sort -V); do
		local index=$(basename "$f" .in)
		((total++))

		local start_time=$(date +%s%N)
		ASAN_OPTIONS=handle_abort=1 timeout 5 "$exe" < "$f" > /tmp/cp_out
		local exit_code=$?
		local end_time=$(date +%s%N)
		local elapsed_time=$(( (end_time - start_time) / 1000000 ))

		# Handle timeout
		if (( exit_code == 124 )); then
			echo -e "\033[1;37m󱫌  Sample Test #$index:\033[0m \033[1;33mTIME LIMIT EXCEEDED\033[0m (\033[0;33mTime: ${elapsed_time}ms\033[0m)"
			continue
		fi

		# Handle runtime errors
		if (( exit_code != 0 )); then
			echo -e "\033[1;37m  Sample Test #$index:\033[0m \033[1;31mRUNTIME ERROR\033[0m"
			continue
		fi

		if [[ ! -f $dir/$index.out ]]; then
			echo -e "\033[1;37m󱪡  Sample Test #$index:\033[0m \033[1;35mNO EXPECTED OUTPUT\033[0m (\033[0;33mTime: ${elapsed_time}ms\033[0m)"
			cat /tmp/cp_out
			continue
		fi

		cmp -s <(normalize_output < /tmp/cp_out) <(normalize_output < "$dir/$index.out") #case insensitive, ignore trailing spaces
		# cmp -s output.out "${output_file}"
		local checker_status=$?
		# Compare outputs
		if [[ $checker_status -eq 0 ]]; then
			((pass++))
			echo -e "\033[1;37m󰄲  Sample Test #$index:\033[0m \033[1;32mACCEPTED\033[0m (\033[0;33mTime: ${elapsed_time}ms\033[0m)"
		else
			echo -e "\033[1;37m  Sample Test #$index:\033[0m \033[1;31mWRONG ANSWER\033[0m (\033[0;33mTime: ${elapsed_time}ms\033[0m)"
			echo -e "\033[4;36m  Input:\033[0m"
			cat "${f}"
			print_comparison "/tmp/cp_out" "$dir/$index.out"
		fi
	done

	# remove executable after testing
	rm -f "$exe"

	echo -ne "\033[1;36m  Final Score: \033[0m"
	echo -e "\033[1;31m$((total-pass))\033[0m /\033[1;32m $pass\033[0m / \033[1;37m$total\033[0m"
}

# Normalize output for comparison
normalize_output() {
	tr -s ' ' | sed 's/[[:space:]]*$//' | awk 'NF {print}'
}

# =============== PRINT COMPARISON ================
print_comparison() {
	local output="$1" expected="$2"
	local max_lines=$(( $(wc -l < "$output") > $(wc -l < "$expected") ? $(wc -l < "$output") : $(wc -l < "$expected") ))

	# Print the top border and column headers
	echo "┌────┬──────────────────────────────────────┬──────────────────────────────────────┐"
	echo -e  "│ L  │             \033[1;31mOutput\033[0m                   │               \033[1;32mExpected\033[0m               │"
	echo "└────┴──────────────────────────────────────┴──────────────────────────────────────┘"

	# Compare line by line
	for ((line_num=1; line_num<=max_lines; line_num++)); do
		local lineO=$(sed -n "${line_num}p" "$output")
		local lineE=$(sed -n "${line_num}p" "$expected")

	# Apply colors to only the Output column
	if [[ "$lineO" == "$lineE" ]]; then
		printf "│ %-2s │ \033[0;32m%-36s\033[0m │ %-36s │\n" "$line_num" "$lineO" "$lineE"
	else
		printf "│ %-2s │ \033[0;31m%-36s\033[0m │ %-36s │\n" "$line_num" "$lineO" "$lineE"
	fi
	done
	echo "└────┴──────────────────────────────────────┴──────────────────────────────────────┘"
}

stress_test() {
	# Check if all required files exist

	local src dir gen_src slow_src
	src=$1
	dir=$(dirname "$src")
	gen_src=$dir/gen.cpp
	slow_src=$dir/slow.cpp


	for f in "$gen_src" "$slow_src"; do
		[[ -f $f ]] || { echo -e "\033[1;31m  File missing:\033[0m $f"; return 1; }
	done

	local wrong=${src%.*}
	local slow=${slow_src%.*}
	local gen=${gen_src%.*}

	echo -e "\033[1;36m  Preparing stress test:\033[0m"
	echo -e "   ├─ Wrong solution: $src"
	echo -e "   ├─ Slow solution: $slow_src"
	echo -e "   └─ Generator: $gen_src"

	# fast (-O2) builds, so thousands of tests run quickly
	# compile_file "$src" 1      || return 1
	# compile_file "$slow_src" 1 || return 1
	# compile_file "$gen_src" 1  || return 1
	for f in "$src" "$slow_src" "$gen_src"; do
		g++ -std=c++26 -O2 "$f" -o "${f%.*}" || {
			echo -e "\033[1;31m  Compilation failed:\033[0m $f"
			return 1
		}
	done

	# local anim_frames=('⠋' '⠙' '⠹' '⠸' '⠼' '⠴' '⠦' '⠧' '⠇' '⠏')  # Braille spinner
	# local anim_frames=('◇' '◆' '◇' '◆')
	# local anim_frames=('|' '/' '-' '\\')  # Classic spinner
	# local anim_frames=('◐' '◓' '◑' '◒')  # Circle spinner
	# local anim_frames=('▖' '▘' '▝' '▗')  # Quarter block spinner
	# local anim_frames=('⠁' '⠂' '⠄' '⡀' '⢀' '⠠' '⠐' '⠈')  # Dots spinner
	# local anim_frames=('O~~~~' '~O~~~' '~~O~~' '~~~O~' '~~~~O')  # Dots spinner
	# Pacman animation frames (for fun)
	local anim_frames=('ᗧ···' 'ᗧ··' 'ᗧ·' 'ᗧ' 'C·' 'ᗤ·' 'ᗤ··' 'ᗤ···')
	# local anim_frames=('⠋~O~~~ ' '⠙' '⠹' '⠸' '⠼' '⠴' '⠦' '⠧' '⠇' '⠏')
	local anim_index=0
	local num_frames=${#anim_frames[@]}

	for ((testNum=1; ; testNum++)); do
		# Animation
		if (( testNum % 50 == 0 )); then  # Update animation every 50 tests
			anim_char="${anim_frames[anim_index]}"
			printf "\r\033[1;34m  Stress testing:\033[0m [%d] %s" "$testNum" "$anim_char"
			anim_index=$(( (anim_index + 1) % num_frames ))
		fi

		# Generate test case
		"$gen" $testNum > /tmp/input
		"$slow" < /tmp/input > /tmp/outSlow
		"$wrong" < /tmp/input > /tmp/outWrong
		
		if (( testNum == 1 )); then
			echo -e "\033[4;35m  Generated sample:\033[0m"
			cat /tmp/input
		fi

		if ! cmp -s "/tmp/outWrong" "/tmp/outSlow"; then
			echo -e "\r\033[K\033[1;31m  WRONG ANSWER:\033[0m test #$testNum"
			echo -e "\033[4;36m  Input:\033[0m"
			cat /tmp/input
			print_comparison "/tmp/outWrong" "/tmp/outSlow"

			# Ask if the user wants to save it
			echo -ne "\033[1;33m󰡯\033[0m  Save failed test case? (y/N):"
			read -r choice
			if [[ "$choice" =~ ^[Yy]$ ]]; then
				# Save the test case
				local index=1
				while [[ -e $dir/$index.in ]]; do ((index++)); done
				cp "/tmp/input" "$dir/$index.in"
				cp "/tmp/outSlow" "$dir/$index.out"
				echo -e "\033[1;32m  Sample saved:\033[0m $src\033[1;35m[$index]\033[0m"
			fi
			exit
		fi
	done
	# Clear animation line after loop
	echo -ne "\r\033[K"
	echo -e "\033[1;32m󰄲  Passed:\033[0m $TEST_COUNT tests successfully!"
}


[[ $# -eq 0 ]] && { show_help; exit 0; }

case "$1" in
	--help)
		show_help
		;;
	--parse)
		parse_problem "$2"
		exit $?
		;;
	--test|--debug)
		[[ -f $2 ]] || { echo -e "\033[1;31m󱙑  Missing source file\033[0m: For help run \033[1;33mCPA --help\033[0m"; exit 1; }
		compile_file "$2" "$1" || exit 1
		run_test "$2"
		;;
	--stress)
		[[ -f $2 ]] || { echo -e "\033[1;31m󱙑  Missing source file\033[0m: For help run \033[1;33mCPA --help\033[0m"; exit 1; }
		stress_test "$2"
		exit $?
		;;
	*)
		echo -e "\033[1;31m  Unknown command [$1]:\033[0m For help run \033[1;33mCPA --help\033[0m"
		exit 1
		;;
esac