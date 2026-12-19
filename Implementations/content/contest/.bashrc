alias clr="printf '\33c'"
co() { g++ -std=c++17 -O2 -Wall -Wextra -Wshadow -Wconversion -o $1 $1.cpp; }
run() { co $1 && ./$1; }

co() { g++ -std=gnu++17 -Wall -Wextra -Wshadow -Wconversion -O2 -g -DLOCAL -fsanitize=address,undefined -D_GLIBCXX_DEBUG $1.cpp -o $1; }
r() { co $1 && ./$1; }
t() { d=$(dirname $1); co $1 && ASAN_OPTIONS=handle_abort=1 timeout 5 ./$1 < $d/i | diff -y -W69 - $d/o; }